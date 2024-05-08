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
    //added x,y for 1.8
    int gridX;

    int gridY;

    int cell;
};

