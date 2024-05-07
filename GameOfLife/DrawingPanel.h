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


};

