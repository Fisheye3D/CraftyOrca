#include "CraftbotFlowLink.hpp"

#include <iomanip>
#include <iterator>
#include <sstream>
#include <utility>

#include <boost/algorithm/string/predicate.hpp>
#include <boost/beast/core/detail/base64.hpp>
#include <boost/filesystem/fstream.hpp>
#include <boost/format.hpp>
#include <boost/log/trivial.hpp>
#include <nlohmann/json.hpp>
#include <openssl/sha.h>
#include <wx/secretstore.h>

#include "libslic3r/PrintConfig.hpp"
#include "slic3r/GUI/I18N.hpp"
#include "Http.hpp"

namespace Slic3r {

namespace {

wxString credential_service(const std::string& host) { return wxString::FromUTF8("OrcaSlicer/CraftBot Flow/" + host); }

std::string sha256_hex(const std::string& input)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(input.data()), input.size(), hash);

    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (unsigned char byte : hash)
        out << std::setw(2) << int(byte);
    return out.str();
}

std::string base64(const std::string& input)
{
    namespace base64 = boost::beast::detail::base64;
    std::string out(base64::encoded_size(input.size()), '\0');
    out.resize(base64::encode(out.data(), input.data(), input.size()));
    return out;
}

} // namespace

CraftbotFlowLink::CraftbotFlowLink(DynamicPrintConfig* config)
    : m_host(config->opt_string("print_host"))
    , m_username(config->opt_string("printhost_user"))
    , m_password(config->opt_string("printhost_password"))
{
    if (!m_password.empty() || m_host.empty())
        return;

    wxSecretStore store = wxSecretStore::GetDefault();
    wxString      stored_user;
    wxSecretValue secret;
    if (store.IsOk() && store.Load(credential_service(m_host), stored_user, secret) && secret.IsOk()) {
        if (m_username.empty())
            m_username = stored_user.ToUTF8().data();
        m_password.assign(static_cast<const char*>(secret.GetData()), secret.GetSize());
    }
}

const char* CraftbotFlowLink::get_name() const { return "CraftBot Flow"; }

wxString CraftbotFlowLink::get_test_ok_msg() const { return _L("CraftBot Flow is reachable."); }

wxString CraftbotFlowLink::get_test_failed_msg(wxString& msg) const
{
    return wxString::Format("%s: %s", _L("Could not reach the CraftBot Flow"), msg);
}

bool CraftbotFlowLink::test(wxString& curl_msg) const
{
    bool success = true;
    auto http    = Http::get(make_url("login"));
    http.on_error([&](std::string body, std::string error, unsigned status) {
        BOOST_LOG_TRIVIAL(error) << boost::format("%1%: Connection test failed: %2%, HTTP %3%") % get_name() % error % status;
        curl_msg = format_error(body, error, status);
        success  = false;
    });
    http.perform_sync();
    return success;
}

bool CraftbotFlowLink::upload(PrintHostUpload upload_data, ProgressFn progress_fn, ErrorFn error_fn, InfoFn info_fn) const
{
    boost::filesystem::ifstream file(upload_data.source_path, std::ios::binary);
    if (!file) {
        error_fn(_L("Could not open the G-code file."));
        return false;
    }
    std::string gcode{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};

    // The printer keeps its files in one folder.
    const std::string filename = upload_data.upload_path.filename().string();

    bool success = true;
    auto http    = Http::post(make_url("remoteupload"));
    set_headers(http);
    http.header("Content-Type", "application/octet-stream")
        .header("Content-Length", std::to_string(gcode.size()))
        .header("Name", filename)
        .set_post_body(gcode)
        .on_progress([&](Http::Progress progress, bool& cancel) {
            progress_fn(std::move(progress), cancel);
            if (cancel)
                success = false;
        })
        .on_error([&](std::string body, std::string error, unsigned status) {
            BOOST_LOG_TRIVIAL(error) << boost::format("%1%: Upload failed: %2%, HTTP %3%") % get_name() % error % status;
            error_fn(format_error(body, error, status));
            success = false;
        })
        .perform_sync();

    if (success && upload_data.post_action == PrintHostPostUploadAction::StartPrint) {
        wxString msg;
        success = start_print(msg, filename);
        if (!success)
            error_fn(std::move(msg));
    }
    return success;
}

bool CraftbotFlowLink::start_print(wxString& msg, const std::string& filename) const
{
    bool success = true;
    auto http    = Http::post(make_url("remotestartprint"));
    set_headers(http);
    http.header("Content-Type", "application/json")
        .set_post_body(nlohmann::json{{"fileName", filename}}.dump())
        .on_error([&](std::string body, std::string error, unsigned status) {
            BOOST_LOG_TRIVIAL(error) << boost::format("%1%: Start print failed: %2%, HTTP %3%") % get_name() % error % status;
            msg     = format_error(body, error, status);
            success = false;
        })
        .perform_sync();
    return success;
}

void CraftbotFlowLink::set_headers(Http& http) const
{
    http.remove_header("Accept");
    http.header("User-Agent", "CraftWare").header("Cache-Control", "no-cache");
    if (m_password.empty())
        return;
    // The printer checks a salted hash of the password instead of the password itself.
    const std::string password_hash = sha256_hex("flow_admin_" + m_password);
    const std::string token         = sha256_hex("-" + m_username + "-" + password_hash + "-");
    http.header("Authorization", "Basic " + base64(m_username + ":" + token));
}

std::string CraftbotFlowLink::make_url(const std::string& path) const
{
    const bool        has_scheme = boost::starts_with(m_host, "http://") || boost::starts_with(m_host, "https://");
    const std::string base       = has_scheme ? m_host : "http://" + m_host;
    return boost::ends_with(base, "/") ? base + path : base + "/" + path;
}

bool CraftbotFlowLink::save_password(const std::string& host, const std::string& username, const std::string& password)
{
    wxSecretStore store = wxSecretStore::GetDefault();
    return store.IsOk() && store.Save(credential_service(host), wxString::FromUTF8(username), wxSecretValue(password.size(), password.data()));
}

} // namespace Slic3r
