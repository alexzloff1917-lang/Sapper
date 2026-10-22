#pragma once
#include <string>

#ifdef LOGGER_EXPORTS
#define LOGGER_API __declspec(dllexport)
#else
#define LOGGER_API __declspec(dllimport)
#endif
extern "C"{
   LOGGER_API void logger(const char* funcType, const char* text, int id;
}