#pragma once
#include "wx/wx.h"
#include "Window.h"
#include "Settings.h"

class DrawingPanel :
    public wxPanel
{
private:

    void OnPaint(wxPaintEvent& _Paint);
    
    int cellW;

    int cellH;

    int _gridSize = settingsPtr->GridSize;

    Settings* settingsPtr;

    std::vector<std::vector<bool>>& _gameBoard;
    
public:

    DrawingPanel(wxWindow* window, wxSize size, std::vector<std::vector<bool>>& gameBoardRef);

    ~DrawingPanel();

    void SetSize(const wxSize& _size);

    void setGridsize(int _newSize);

    void setSettings(Settings* _setting);


    explicit DrawingPanel(std::vector<std::vector<bool>>& gameBoardRef);

    void OnMouseUp(wxMouseEvent& _event);

    wxDECLARE_EVENT_TABLE();
};

