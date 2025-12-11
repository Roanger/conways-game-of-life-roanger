#pragma once

#include <wx/wx.h>
#include "Window.h"

class App : public wxApp
{
private:

public:
	App();
	~App();
	virtual bool OnInit();
};

