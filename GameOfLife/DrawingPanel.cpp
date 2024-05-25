#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"
#include <ctime>
#include <cstdlib>

wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
EVT_LEFT_UP(DrawingPanel::OnMouseUp)
wxEND_EVENT_TABLE()

//adding the vector of vectors in here had me worried but it allowed me to initialize everything.
DrawingPanel::DrawingPanel(wxWindow* window, wxSize size, Settings* settings, std::vector<std::vector<bool>>& gameBoardRef, std::vector<std::vector<int>>& _neighbors)
	: wxPanel(window, wxID_ANY, wxPoint(0, 0), size), cellW(), cellH(), _gameBoard(gameBoardRef), _neighbors(_neighbors)
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);

	settingsPtr = settings;
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::SetSize(const wxSize& _Size)
{
	wxPanel::SetSize(_Size);

	Refresh();
}

void DrawingPanel::Randomize()
{
	srand(time(0));

	for (int i = 0; i < settingsPtr->_gridSize; i++)
	{
		for (int j = 0; j < settingsPtr->_gridSize; j++)
		{
			if (rand() % 100 < 45 == 0) // 45%
				_gameBoard[i][j] = true;
			else
				_gameBoard[i][j] = false;
		}
	}

	Refresh();
}

void DrawingPanel::RndomizewithSeed()
{
	srand(settingsPtr->mseed);

	for (int i = 0; i < settingsPtr->_gridSize; i++)
	{
		for (int j = 0; j < settingsPtr->_gridSize; j++)
		{
			if (rand() % 2 == 0) // 50% chance of being alive
				_gameBoard[i][j] = true;
			else
				_gameBoard[i][j] = false;
		}
	}

	Refresh();
}





void DrawingPanel::setGridsize(int _newSize)
{
	settingsPtr->_gridSize = _newSize;
}

DrawingPanel::DrawingPanel(std::vector<std::vector<bool>>& gameBoardRef) : _gameBoard(gameBoardRef), _neighbors(_neighbors)
{
	for (int i = 0; i < settingsPtr->_gridSize; i++)
	{
		std::vector<bool> _row(settingsPtr->_gridSize, false);//set every cell to false

		_gameBoard.push_back(_row);
	}
}

void DrawingPanel::OnMouseUp(wxMouseEvent& _event)
{
	int _mouseX = _event.GetX();//mouse coords

	int _mouseY = _event.GetY();

	wxSize panelSize = GetSize();//cell W and H

	int cellW = panelSize.x / settingsPtr->_gridSize;

	int cellH = panelSize.y / settingsPtr->_gridSize;

	int _row = _mouseY / cellH;//get row and col

	int _col = _mouseX / cellW;

	if (_row >= 0 && _row < settingsPtr->_gridSize && _col >= 0 && _col < settingsPtr->_gridSize)
	{
		_gameBoard[_row][_col] = !_gameBoard[_row][_col];//it works!

		Refresh();
	}
}

void DrawingPanel::OnPaint(wxPaintEvent& _Paint)
{
	wxAutoBufferedPaintDC dc(this);

	dc.Clear();

	wxGraphicsContext* gc = wxGraphicsContext::Create(dc);

	if (!gc)
	{
		return;
	}
	//gc->SetFont(wxFontInfo(8), *wxRED);
	//gc->SetPen(*wxRED_PEN);
	gc->SetPen(wxPen(settingsPtr->GetGridColor()));

	int windowW, windowH;

	GetSize(&windowW, &windowH);

	this->cellW = windowW / settingsPtr->_gridSize;
	this->cellH = windowH / settingsPtr->_gridSize;

	for (int i = 0; i < settingsPtr->_gridSize; i++)
	{
		for (int j = 0; j < settingsPtr->_gridSize; j++)
		{
			float x = j * this->cellW;

			float y = i * this->cellH;

			bool _IsAlive = _gameBoard[i][j];

			if (_IsAlive)//set the brush based on the gameboard.
				gc->SetBrush(wxBrush(settingsPtr->GetLivingColor()));
			else
				gc->SetBrush(wxBrush(settingsPtr->GetDeadColor()));

			gc->DrawRoundedRectangle(x, y, this->cellW, this->cellH, 2);

			

			if (settingsPtr->_showNeighborCount) 
			{
				
				int _neighborCount = _neighbors[i][j]; // Retrieve neighbor count
				if (_IsAlive || _neighborCount > 0) 
				{

					wxString countStr = wxString::Format("%d", _neighborCount);
					//wxFont neighborFont(8, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_MEDIUM);
					gc->SetFont(wxFontInfo(8), *wxRED);
					//gc->SetFont(neighborFont, *wxRED);
					double _textWidth, _textHeight;
					gc->GetTextExtent(countStr, &_textWidth, &_textHeight);

					double _textX = x + (this->cellW - _textWidth) / 2;
					double _textY = y + (this->cellH - _textHeight) / 2;

					// Render the text

					dc.DrawText(countStr, _textX, _textY);
				}
				
				
			}
		}
	}
}