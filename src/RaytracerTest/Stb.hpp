#pragma once

namespace stb
{
	bool WritePNG(char const* filename, int x, int y, int comp, const void* data, int stride);
}
