#include "fileMapReader.h"

#include <string>
#include <fstream>
#include <vector>
#include <limits>

#include <vector2d.h>

#ifdef _WIN32
void readMap(const wchar_t* filename, 
             HeightMap &cells )
#else
void readMap(const char* filename, 
            HeightMap &cells)
#endif
{
	std::wstreambuf* backup = std::wcin.rdbuf();
	std::wifstream file;
	file.open(filename);
	if (!file.is_open())
		throw custom_exception( std::string("file not exist") );
	std::wcin.rdbuf(file.rdbuf());

	std::vector<HMPoint> points;
	float step;
	Vector2D min;
	Vector2D max;
	file >> step;
	min.x = min.y = std::numeric_limits<float>::max();
	max.x = max.y = std::numeric_limits<float>::min();
	while (!file.eof())
	{
		float x, h, y;
		file >> x >> h >> y;
		points.push_back(HMPoint(x, h, y));
		if (x < min.x)
			min.x = x;
		if (x > max.x)
			max.x = x;
		if (y < min.y)
			min.y = y;
		if (y > max.y)
			max.y = y;
	}
	std::wcin.rdbuf(backup);

	cells.init(points, step, min, max);
}

custom_exception::custom_exception(const std::string& _message):
	std::runtime_error(_message.c_str())
{
}

