#pragma once

// Rectangle as two triangles (6 vertices)
const float rectangle[] = {
	-0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // top-left
	-0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom-left
	 0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right

	-0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // top-left
	 0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right
	 0.5f,  0.5f, 0.0f, 1.0f, 1.0f, 0.0f  // top-right
};