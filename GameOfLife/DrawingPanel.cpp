#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"


DrawingPanel::DrawingPanel(wxWindow* window) : wxPanel(window, wxID_ANY, wxPoint(10,10), wxSize(800,600))
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);

	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::OnPaint(wxPaintEvent& Paint)
{
	wxAutoBufferedPaintDC dc(this);

	dc.Clear();

	wxGraphicsContext* gc = wxGraphicsContext::Create(dc);

	if(!gc) 
	{
		return;
	}

	gc->SetPen(*wxBLACK_PEN);

	gc->SetBrush(*wxWHITE_BRUSH);

	gc->DrawRectangle(3, 3, 100, 100);

	gc->DrawRoundedRectangle(3, 110, 85, 85, 5);

	gc->DrawEllipse(110, 3, 99, 99);

}


