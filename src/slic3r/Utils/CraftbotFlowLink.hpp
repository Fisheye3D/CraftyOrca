#ifndef slic3r_CraftbotFlowLink_hpp_
#define slic3r_CraftbotFlowLink_hpp_

#include <string>
#include <wx/string.h>

#include "PrintHost.hpp"

namespace Slic3r {

class DynamicPrintConfig;
class Http;

// Network upload to CraftBot Flow printers, over the interface CraftWare uses:
//   GET  /login             -- connection test
//   POST /remoteupload      -- raw G-code body, file name in the "Name" header
//   POST /remotestartprint  -- {"fileName": ...}
class CraftbotFlowLink : public PrintHost
{
public:
    explicit CraftbotFlowLink(DynamicPrintConfig* config);
    ~CraftbotFlowLink() override = default;

    const char*                get_name() const override;
    bool                       test(wxString& curl_msg) const override;
    wxString                   get_test_ok_msg() const override;
    wxString                   get_test_failed_msg(wxString& msg) const override;
    bool                       upload(PrintHostUpload upload_data, ProgressFn progress_fn, ErrorFn error_fn, InfoFn info_fn) const override;
    bool                       has_auto_discovery() const override { return false; }
    bool                       can_test() const override { return true; }
    PrintHostPostUploadActions get_post_upload_actions() const override { return PrintHostPostUploadAction::StartPrint; }
    std::string                get_host() const override { return m_host; }

    // Stores the password in the system credential store, keyed by the host. False when there is none.
    static bool save_password(const std::string& host, const std::string& username, const std::string& password);

private:
    std::string make_url(const std::string& path) const;
    void        set_headers(Http& http) const;
    bool        start_print(wxString& msg, const std::string& filename) const;

    std::string m_host;
    std::string m_username;
    std::string m_password;
};

} // namespace Slic3r

#endif
