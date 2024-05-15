#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
wxEND_EVENT_TABLE()


//adding the vector of vectors in here had me worried but it allowed me to initialize everything.
DrawingPanel::DrawingPanel(wxWindow* window, wxSize size, std::vector<std::vector<bool>>& gameBoardRef)
	: wxPanel(window, wxID_ANY, wxPoint(0, 0), size), gridX(15), gridY(15), cellW(), cellH(), _gameBoard(gameBoardRef)
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);

	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);

	this->Bind(wxEVT_LEFT_UP, &DrawingPanel::OnMouseUp, this);
	
}

DrawingPanel::~DrawingPanel()
{

}

void DrawingPanel::SetSize(const wxSize& _Size)
{
	wxPanel::SetSize(_Size);

	Refresh();
}

void DrawingPanel::setGridsize(int _newSize)
{
	_gridSize = _newSize;
}

DrawingPanel::DrawingPanel(std::vector<std::vector<bool>>& gameBoardRef) : _gameBoard(gameBoardRef)
{
	for (int i = 0; i < _gridSize; i++)
	{
		std::vector<bool> _row(_gridSize, false);//set every cell to false

		_gameBoard.push_back(_row);
	}
}

void DrawingPanel::OnMouseUp(wxMouseEvent& _event)
{
	int _mouseX = _event.GetX();//mouse coords

	int _mouseY = _event.GetY();

	wxSize panelSize = GetSize();//cell W and H

	int cellW = panelSize.x / _gridSize;

	int cellH = panelSize.y / _gridSize;

	int _row = _mouseY / cellH;//get row and col

	int _col = _mouseX / cellW;

	if (_row >= 0 && _row < _gridSize && _col >= 0 && _col < _gridSize) 
	{
		_gameBoard[_row][_col] = !_gameBoard[_row][_col];//i think that this will turn on/off a tile

		Refresh();
	}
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

	//gc->SetBrush(*wxWHITE_BRUSH); this has been moved down 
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

			if (_gameBoard[i][j])//set the brush based on the gameboard.
				gc->SetBrush(*wxBLUE_BRUSH);
			else
				gc->SetBrush(*wxWHITE_BRUSH);

			gc->DrawRectangle(x, y, this->cellW, this->cellH);
		}
	}

}




