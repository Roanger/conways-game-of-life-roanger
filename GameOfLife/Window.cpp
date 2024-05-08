#include "Window.h"
#include "DrawingPanel.h"
//set window size back to 200 x 200 for 1.8
Window::Window() :wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(0,0), wxSize(200, 200))
{
	DrawingPanel* drawingPanel = new DrawingPanel(this);
}

Window::~Window()
{

}
