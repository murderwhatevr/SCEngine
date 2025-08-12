#pragma once

#include "Window.h"
#include "Camera.h"

namespace sc
{
	class Command
	{
	public:
		virtual ~Command() = default;
		virtual void Execute(float dt) = 0;
	};
}