#ifndef FINDPATH3D_H
#define FINDPATH3D_H

#include <QMainWindow>
#include <QtGui>
#include <QApplication>
#include <QLabel>
#include <QLineEdit>

//#include "ui_findpath3d.h"
#include "../gl_renderer/glmapview.h"
#include "../kfp_algo/Scene.h"

class findPath3D : public QMainWindow
{
	Q_OBJECT
public:
	findPath3D(QWidget *parent = 0, Qt::WindowFlags flags = 0);
	~findPath3D();

private:
	QWidget *centralWidget;
	//Ui::findPath3DClass ui;
	QLabel* m_label;
	QLineEdit* m_lineEdit;
	GLMapView *vw;
	Scene *scn;
	QString m_filePath;
public slots:
	void onMapOpen();
	void onMapCreate();
	void onFindPath();
};

#endif // FINDPATH3D_H
