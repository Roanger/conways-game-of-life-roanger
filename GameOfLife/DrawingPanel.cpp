#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

//ok i have made some adjustments here wxPanel(window, wxID_ANY) does not seem to need all the param i had in it before
DrawingPanel::DrawingPanel(wxWindow* window) : wxPanel(window, wxID_ANY), gridX(15), gridY(15), cellW(), cellH()//1.9 added cellW and cellH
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
	//1.9 calculate the size based on the panel
	int windowW, windowH;
	//use GetSize to find the width and height from wxWindow
	GetSize(&windowW, &windowH);

	int cellW = windowW / gridX;
	int cellH = windowH / gridY;

	
	//im sure we will build on this later but i get my grid for now
	for (int i = 0; i < gridY; i++)
	{
		for (int j = 0; j < gridX; j++)
		{
			int x = j * cellW;

			int y = i * cellH;

			gc->DrawRectangle(x, y, cellW, cellH);
		}
	}


	//gc->DrawRectangle(3, 3, 100, 100);

	//gc->DrawRoundedRectangle(3, 110, 85, 85, 5); //these were used for 1.7 testing

	//gc->DrawEllipse(110, 3, 99, 99);

}


