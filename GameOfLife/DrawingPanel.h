#pragma once
#include "wx/wx.h"
class DrawingPanel :
    public wxPanel
{
private:

    void OnPaint(wxPaintEvent& _Paint);
    //added x,y and cell for 1.8
    // Removing gridx,y allowed me to call setsize properly!
    //int gridX;
    //int gridY;
    //added cellW and cellH for 1.9 and deleted cell
    int cellW;

    int cellH;

    int _gridSize = 15;

    std::vector<std::vector<bool>>& _gameBoard;
    
public:

    DrawingPanel(wxWindow* window, wxSize size, std::vector<std::vector<bool>>& gameBoardRef);

    ~DrawingPanel();

    void SetSize(const wxSize& _size);

    void setGridsize(int _newSize);

    explicit DrawingPanel(std::vector<std::vector<bool>>& gameBoardRef);

    void OnMouseUp(wxMouseEvent& _event);

    wxDECLARE_EVENT_TABLE();
};

