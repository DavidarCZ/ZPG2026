/**
 * @file triangle.h
 *
 * @brief Triangle model
 *
 * @details  Command for rendering
 *           glDrawArrays(GL_TRIANGLES, 0, 3);
 **/
#pragma once

const float triangle[] = {
    0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
   -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
};