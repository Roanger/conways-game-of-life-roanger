#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
class Window :
    public wxFrame
{
private:

    std::vector<std::vector<bool>> _gameBoard;

    int _gridSize = 200;
   
public:

    Window();

    ~Window();

    void OnSizeChange(wxSizeEvent& _event);

    void initializeGrid();

    wxDECLARE_EVENT_TABLE();
    
    
    
    
};





