#pragma once  
#include <wx-3.2/wx/wx.h>
#include <wx/event.h>
#include <wx/gtk/choice.h>
#include <wx/string.h>
#include <wx/utils.h>

class MainFrame : public wxFrame
{
public:
  MainFrame(const wxString& title);
private:
  void onStartClick(wxCommandEvent& evt);
  void onStopClick(wxCommandEvent& evt);
  void amntChange(wxCommandEvent& evt);
  void clkDelay(wxCommandEvent& evt);
  void infClk(wxCommandEvent& evt);
  void infTimer(wxTimerEvent& evt);

  bool ydotoolCheck();

  wxArrayString clickType;
  wxChoice* typeSelect;
  wxCheckBox* infCheck;
  bool infBool;
  wxTimer i_timer;

  wxDECLARE_EVENT_TABLE();
};
