#include "wxMainWindow.h"

#include <wx/wx.h>

#include "AppConfig.h"
#include "FhmAnalytics.h"
#include "wxAppConfig.h"
#include "wxPlayerGrid.h"

wxMainWindow::wxMainWindow()
  : wxFrame(nullptr, wxID_ANY, "fhm-analytics v0.4.0")
  , mAppConfigWidget{ new wxAppConfig(this) }
  , mPlayerGrid{ new wxPlayerGrid(this) }
{
    Maximize(true);

    wxMenuBar* menuBar = new wxMenuBar;
    wxMenu* configMenu = new wxMenu;
    wxMenuItem* folderPath = configMenu->Append(wxID_ANY, "Change Folder Path\tCtrl+O");
    wxMenuItem* modifyConfig = configMenu->Append(wxID_ANY, "Modify Config File\tCtrl+F");
    menuBar->Append(configMenu, "&Config");

    wxMenu* reloadMenu = new wxMenu;
    wxMenuItem* reloadAll = reloadMenu->Append(wxID_ANY, "Reload All");
    wxMenuItem* reloadDefault = reloadMenu->Append(wxID_ANY, "Reload Teams");
    wxMenuItem* reloadFA = reloadMenu->Append(wxID_ANY, "Reload Free Agents");
    menuBar->Append(reloadMenu, "&Reload");

    SetMenuBar(menuBar);

    wxBoxSizer* mainSizer = new wxBoxSizer(wxHORIZONTAL);
    mainSizer->Add(mPlayerGrid, 1, wxEXPAND);
    SetSizer(mainSizer);

    Bind(
      wxEVT_MENU, [this](wxCommandEvent&) { askNewFolderPath(); }, folderPath->GetId());
    Bind(
      wxEVT_MENU,
      [this](wxCommandEvent&) { mAppConfigWidget->Show(); },
      modifyConfig->GetId());

    Bind(
      wxEVT_MENU,
      [this](wxCommandEvent&) { FhmAnalytics::loadGameFiles(); },
      reloadAll->GetId());
    Bind(
      wxEVT_MENU,
      [this](wxCommandEvent&) { FhmAnalytics::loadTeams(false); },
      reloadDefault->GetId());
    Bind(
      wxEVT_MENU,
      [this](wxCommandEvent&) { FhmAnalytics::loadTeams(true); },
      reloadFA->GetId());
}

void wxMainWindow::setPlayers(const std::vector<Player_t>& players)
{
    mPlayerGrid->setPlayers(players);
}

void wxMainWindow::askNewFolderPath()
{
    wxDirDialog directoryDialog(
      NULL, "Pick Your Save Folder", "", wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);

    if (directoryDialog.ShowModal() != wxID_OK) {
        return;
    }
    std::string path = directoryDialog.GetPath().ToStdString();
    std::replace(path.begin(), path.end(), '\\', '/');

    AppConfig_t config = AppConfig::settings();
    config.folderPath = path;
    AppConfig::validate(config);

    FhmAnalytics::loadGameFiles();
}
