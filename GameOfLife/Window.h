#pragma once
#include "wx/wx.h"
#include "DrawingPanel.h"
#include <vector>
#include "play.xpm"
#include "pause.xpm"
#include "next.xpm"
#include "trash.xpm"

class Window :
    public wxFrame
{
private:

    std::vector<std::vector<bool>> _gameBoard;

    std::vector<std::vector<bool>> _sandbox;

    int _gridSize = 15;

    void UpdateStatusText();//method for status

    void initializeGrid();

    int _generationCount;

    int _livingCellCount;

    wxStatusBar* _statusBar;

    wxToolBar* _toolbar;

    DrawingPanel* _drawingPanel;//ive added this back in attempt to fix setSize 
   
public:

    Window();

    ~Window();

    void OnSizeChange(wxSizeEvent& _event);

    void OnPlay(wxCommandEvent& _event);

    void OnPause(wxCommandEvent& _event);

    void OnNext(wxCommandEvent& _event);

    void OnTrash(wxCommandEvent& _event);

    int CountNeighbors(int _row, int _col);

    void NextGeneration();

    wxDECLARE_EVENT_TABLE();
    
    
    
};





