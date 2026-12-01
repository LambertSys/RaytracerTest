#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include "Stb.hpp"

namespace stb
{
	bool WritePNG(char const* filename, int x, int y, int comp, const void* data, int stride)
	{
		return (bool)stbi_write_png(filename, x, y, comp, data, stride);
	}
}

