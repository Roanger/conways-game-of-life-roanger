#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
	EVT_PAINT(DrawingPanel::OnPaint)
wxEND_EVENT_TABLE()


//ok i have made some adjustments here wxPanel(window, wxID_ANY) does not seem to need all the param i had in it before
DrawingPanel::DrawingPanel(wxWindow* window, wxSize size) : wxPanel(window, wxID_ANY, wxPoint(0,0), size), gridX(15), gridY(15), cellW(), cellH()//1.9 added cellW and cellH
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);

	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);

	
}

DrawingPanel::~DrawingPanel()
{

}

void DrawingPanel::SetSize(const wxSize& _Size)
{
	wxPanel::SetSize(_Size);

	Refresh();
}



void DrawingPanel::OnPaint(wxPaintEvent& _Paint)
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

	this->cellW = windowW / gridX;
	this->cellH = windowH / gridY;


	//im sure we will build on this later but i get my grid for now
	for (int i = 0; i < gridY; i++)
	{
		for (int j = 0; j < gridX; j++)
		{
			float x = j * this->cellW;

			float y = i * this->cellH;

			gc->DrawRectangle(x, y, this->cellW, this->cellH);
		}
	}

}




