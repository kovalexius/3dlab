#pragma once

#include <string>
#include <stdexcept>

#include "Heightmap.h"

#ifdef _MSC_VER
#define noexcept
#endif

//! Читает карту из файла 
/*! Вход:     
 *          filename - имя файла
   Выход:
            height_map - двумерный массив объектов типа Cell */
#ifdef _WIN32
void readMap(const wchar_t* filename, HeightMap &height_map);
#else
void readMap(const char* filename, HeightMap &height_map);
#endif

class custom_exception : public std::runtime_error
{
public:
	custom_exception(const std::string& message);
};