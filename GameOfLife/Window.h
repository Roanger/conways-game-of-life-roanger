#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
class Window :
    public wxFrame
{
private:

    

   
public:

    Window();

    ~Window();

    void OnSizeChange(wxSizeEvent& _event);

    wxDECLARE_EVENT_TABLE();
    
    
    
    
};





