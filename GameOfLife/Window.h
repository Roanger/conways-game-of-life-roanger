#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
class Window :
    public wxFrame
{
private:

    std::vector<std::vector<bool>> _gameBoard;

    int _gridSize = 15;

    wxStatusBar* _statusBar;
   
public:

    Window();

    ~Window();

    void OnSizeChange(wxSizeEvent& _event);

    void initializeGrid();

    void UpdateStatusText();//method for status

    int _generationCount;

    int _livingCellCount;

    

    wxDECLARE_EVENT_TABLE();
    
    
    
    
};





