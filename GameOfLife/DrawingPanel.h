#pragma once
#include "wx/wx.h"
class DrawingPanel :
    public wxPanel
{
public:

    DrawingPanel(wxWindow* window);

    ~DrawingPanel();

private:

    void OnPaint(wxPaintEvent& Paint);
    //added x,y and cell for 1.8
    int gridX;

    int gridY;

    int cell;
};

