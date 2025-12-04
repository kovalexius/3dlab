#include <QApplication>
#include <iostream>

#include "widgets/findpath3d.h"
#include <Geometry.h>

//#include "my_dialog.h"

class AA
{
public:
    AA(){ std::cout << "AA" << std::endl;}
    int i;
    int j;
};

int main(int argc, char *argv[])
{
    /*
    Vector3D A( -2, 1, 4 );
    Vector3D B( -2, 3, 1 );

    Vector3D C( 0, 1, -4 );
    Vector3D D( 1, -1, 2 );

    double res = twoDirectDistanceFast( A, B, C, D );

    A = Vector3D( 5, 0, 0 );
    B = Vector3D( 0, 0, 0 );

    C = Vector3D( 0, 5, 0 );
    D = Vector3D( 0, 0, 0 );

    res = twoDirectDistanceFast( A, B, C, D );

    A = Vector3D( 0, 0, 0 );
    B = Vector3D( 5, 0, 0 );

    C = Vector3D( 0, 0, 6 );
    D = Vector3D( 5, 0, 6 );

    res = twoDirectDistanceFast( A, B, C, D );
    */
    

	/*
    Vector3D point_plane(0,0,0);
    Vector3D normal_plane(1,0,0);
    Vector3D dst;
    Vector3D A(6,0,0);
    Vector3D B(1,0,0);
    std::cout << " CrossPointLineAndPlane() = " << CrossPointLineAndPlane( &dst, point_plane, normal_plane, A, B ) << std::endl;
	*/

#ifdef _WIN32
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
#endif
	setlocale(LC_ALL, "Rus");

    QApplication app(argc, argv);

	//MyDialog dlg;
	//dlg.exec();
	//int result = dlg.result();
	//std::cout << "result: " << result << std::endl;

    findPath3D widget;
    widget.show();
    return app.exec();
}
