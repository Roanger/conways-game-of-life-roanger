#include "Window.h"
#include "DrawingPanel.h"

Window::Window() :wxFrame(nullptr, wxID_ANY, "Game of Life!", wxPoint(10,10), wxSize(800, 600))
{
	DrawingPanel* drawingPanel = new DrawingPanel(this);
}

Window::~Window()
{

}
