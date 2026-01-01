#include "head.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <wx-3.2/wx/wx.h>
#include <wx/arrstr.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/gdicmn.h>
#include <wx/generic/panelg.h>
#include <wx/gtk/button.h>
#include <wx/gtk/checkbox.h>
#include <wx/gtk/choice.h>
#include <wx/gtk/font.h>
#include <wx-3.2/wx/spinctrl.h>
#include <wx/gtk/frame.h>
#include <wx/gtk/msgdlg.h>
#include <wx/gtk/spinctrl.h>
#include <wx/gtk/stattext.h>
#include <wx/log.h>
#include <wx/msgdlg.h>
#include <wx/range.h>
#include <wx/string.h>
#include <wx/timer.h>
#include <wx/utils.h>
#include <wx/evtloop.h>

class MyApp : public wxApp 
{
  public:
    virtual bool OnInit();
};

wxIMPLEMENT_APP(MyApp);

int ClkAmnt;
int ClkDly;
std::string socketPATH = "$HOME/.ydotool_socket";

bool MyApp::OnInit() 
{
  MainFrame* mainFrame = new MainFrame("Hylin Clicker");

  mainFrame->Show(true);

  wxExecute("ydotoold");

  return true;
}


enum IDs {
  ID_TIMER = 2,
  ID_INFCHECK = 3
};

wxBEGIN_EVENT_TABLE(MainFrame, wxFrame)
  EVT_TIMER(ID_TIMER, MainFrame::infTimer)
  EVT_CHECKBOX(ID_INFCHECK, MainFrame::infClk)
wxEND_EVENT_TABLE()

MainFrame::MainFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, "Hylin Clicker"), infBool(false), i_timer(this, ID_TIMER) {
  SetSize(800, 470);
  SetMinSize(GetSize());
  SetMaxSize(GetSize());
  SetFocus();

  wxPanel* panel = new wxPanel(this);

  wxButton* startBtn = new wxButton(panel, wxID_ANY, "Start", wxPoint(100, 350), wxSize(140, 60));
  startBtn->Bind(wxEVT_BUTTON, &MainFrame::onStartClick, this);

  wxButton* stopBtn = new wxButton(panel, wxID_ANY, "Stop", wxPoint(550, 350), wxSize(140, 60));
  stopBtn->Bind(wxEVT_BUTTON, &MainFrame::onStopClick, this);

  infCheck = new wxCheckBox(panel, ID_INFCHECK, "Click Infinitely", wxPoint(350, 180));
  infCheck->SetValue(infBool);

  wxStaticText* clkAmtTxt = new wxStaticText(panel, wxID_ANY, "Click amount", wxPoint(170, 100));
  wxStaticText* clkDlyTxt = new wxStaticText(panel, wxID_ANY, "Click Delay (ms)", wxPoint(540, 100));
  wxFont font(wxFontInfo(10).Bold().FaceName("Helvetica"));
  clkAmtTxt->SetFont(font);
  clkDlyTxt->SetFont(font);

  wxSpinCtrl* clickAmnt = new wxSpinCtrl(panel, wxID_ANY, "", wxPoint(120, 120), wxSize(190, -1), wxSP_ARROW_KEYS, 0, 2147483647);
  clickAmnt->Bind(wxEVT_SPINCTRL, &MainFrame::amntChange, this);

  wxSpinCtrl* clickDelay = new wxSpinCtrl(panel, wxID_ANY, "", wxPoint(500, 120), wxSize(190, -1), wxSP_ARROW_KEYS, 0, 2147483647);  
  clickDelay->Bind(wxEVT_SPINCTRL, &MainFrame::clkDelay, this);

  clickType.Add("0xC0");
  clickType.Add("0xC1");
  clickType.Add("0xC2");
   
  typeSelect = new wxChoice(panel, wxID_ANY, wxPoint(360, 120), wxSize(100, -1), clickType);
  typeSelect->Select(0);

  typeSelect->SetString(0, "Left Click");
  typeSelect->SetString(1, "Right Click");
  typeSelect->SetString(2, "Middle Click");

  if (!ydotoolCheck()) {
    wxMessageBox("ydotool is not installed. Please install it", "Error", wxOK | wxICON_ERROR);
    Close();
  }

}

void MainFrame::amntChange(wxCommandEvent& evt) {
  ClkAmnt = evt.GetInt(); 
}
void MainFrame::clkDelay(wxCommandEvent& evt) {
  ClkDly = evt.GetInt();
}

void MainFrame::onStartClick(wxCommandEvent& evt) {
  int index = typeSelect->GetSelection();

  if (infBool) {
    i_timer.Start(ClkDly);
  } else {
    i_timer.Stop();
     wxExecute("ydotool click " + clickType[index] + " -r " + std::to_string(ClkAmnt) + " -D "+ std::to_string(ClkDly) + " && pkill ydotool");
  }
}

void MainFrame::onStopClick(wxCommandEvent& evt) {
  wxExecute("pkill ydotool");
}

void MainFrame::infClk(wxCommandEvent& evt) {
  infBool = infCheck->IsChecked();
}
void MainFrame::infTimer(wxTimerEvent& evt) {
  int index = typeSelect->GetSelection();
  wxExecute("ydotool click " + clickType[index] + " 1");
}

bool MainFrame::ydotoolCheck() {
    return system("command -v ydotool >/dev/null 2>&1") == 0;
}


