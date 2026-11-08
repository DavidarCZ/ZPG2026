/**
 * @file main.cpp
 *
 * @author SKL0067
 **/
#include "Core/App.h"

#include <cstdio>
#include <cstdlib>
#include <exception>

int main()
{
	try {
		App app;
		app.run();
	}
	catch (const std::exception& error) {
		fprintf(stderr, "ERROR: %s\n", error.what());
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
