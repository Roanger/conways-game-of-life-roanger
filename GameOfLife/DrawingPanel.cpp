#include "DrawingPanel.h"
#include "wx/graphics.h"
#include "wx/dcbuffer.h"
#include "Window.h"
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

	Refresh();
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
			if (rand() % 100 < 45 == 0) //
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
		//window->CalculateNeighbors();
		//window->CalculateLivingCells();
		//window->RefreshWindow();
	}
	_event.Skip();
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
	if (settingsPtr->_showgrid)
	{
		gc->SetPen(wxPen(settingsPtr->GetGridColor()));
	}
	//gc->SetPen(*wxBLACK_PEN);

	gc->SetFont(wxFontInfo(8), *wxRED);// my grid text is still only black i have no idea about this one.

	int windowW, windowH;

	GetSize(&windowW, &windowH);

	this->cellW = windowW / settingsPtr->_gridSize;
	this->cellH = windowH / settingsPtr->_gridSize;

	_neighbors.resize(_gameBoard.size());
	for (int i = 0; i < _gameBoard.size(); i++)
	{
		_neighbors[i].resize(_gameBoard[i].size());
	}

	for (int i = 0; i < settingsPtr->_gridSize; i++)
	{
		for (int j = 0; j < settingsPtr->_gridSize; j++)
		{
			float x = j * this->cellW;

			float y = i * this->cellH;

			if (i >= 0 && i < _gameBoard.size() && j >= 0 && j < _gameBoard[i].size())
			{
				_IsAlive = _gameBoard[i][j];
			}
			else
			{
				_IsAlive = false;
			}

			if (_IsAlive)//set the brush based on the gameboard.
				gc->SetBrush(wxBrush(settingsPtr->GetLivingColor()));
			else
				gc->SetBrush(wxBrush(settingsPtr->GetDeadColor()));

			gc->DrawRectangle(x, y, this->cellW, this->cellH);

			if (settingsPtr->_showgrid10)
			{
				_solidLines = settingsPtr->_gridSize / 10;

				dc.SetPen(wxColor(0, 0, 0, 64));
				for (int i = 0; i < _solidLines; i++)
				{
					wxPoint vStart(cellW * 10 * (i + 1), 0);
					wxPoint vEnd(cellW * 10 * (i + 1), windowH);
					dc.DrawLine(vStart, vEnd);

					wxPoint hStart(0, cellH * 10 * (i + 1));
					wxPoint hEnd(windowW, cellH * 10 * (i + 1));
					dc.DrawLine(hStart, hEnd);
				}
			}
			if (settingsPtr->_showNeighborCount)
			{
				if (i >= 0 && i < _neighbors.size() && j >= 0 && j < _neighbors[i].size())
				{
					_neighborCount = _neighbors[i][j];
				}

				if (_IsAlive || _neighborCount > 0)
				{
					//gc->SetFont(wxFontInfo(8), *wxRED);
					wxString countStr = wxString::Format("%d", _neighborCount);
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
	delete gc;
	_Paint.Skip();
}