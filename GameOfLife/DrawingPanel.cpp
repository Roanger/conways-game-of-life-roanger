#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

//ok i have made some adjustments here wxPanel(window, wxID_ANY) does not seem to need all the param i had in it before
DrawingPanel::DrawingPanel(wxWindow* window) : wxPanel(window, wxID_ANY), gridX(15), gridY(15), cell(10)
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

	
	//im sure we will build on this later but i get my grid for now
	for (int i = 0; i < gridY; i++)
	{
		for (int j = 1; j < gridX; j++)
		{
			int x = j * cell;

			int y = i * cell;

			gc->DrawRectangle(x, y, cell, cell);
		}
	}


	//gc->DrawRectangle(3, 3, 100, 100);

	//gc->DrawRoundedRectangle(3, 110, 85, 85, 5); //these were used for 1.7 testing

	//gc->DrawEllipse(110, 3, 99, 99);

}


