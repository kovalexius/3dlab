#include "findpath3d.h"
#include "fileMapReader.h"

#include <QFileDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QScrollArea>

#include <list>

findPath3D::findPath3D(QWidget *parent, Qt::WindowFlags flags)
	: QMainWindow(parent, flags),
	scn(nullptr)
{
	//ui.setupUi(this);

	centralWidget = new QWidget(this);
	QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
	centralWidget->setLayout( mainLayout );

	QHBoxLayout* hboxLayout = new QHBoxLayout(centralWidget);

	QPushButton* pButtonOpen = new QPushButton("Открыть карту", centralWidget);
	hboxLayout->addWidget(pButtonOpen);

	m_label = new QLabel(centralWidget);
	m_label->setMinimumSize(400, 0);
	hboxLayout->addWidget(m_label);

	QPushButton* pButtonGenerate = new QPushButton("Отобразить карту", centralWidget);
	hboxLayout->addWidget(pButtonGenerate);

	m_lineEdit = new QLineEdit(centralWidget);
	hboxLayout->addWidget(m_lineEdit);

	QPushButton* pButtonFind = new QPushButton("Найти путь", centralWidget);
	hboxLayout->addWidget(pButtonFind);

	mainLayout->addLayout(hboxLayout);

	QScrollArea* sa = new QScrollArea(centralWidget);

	mainLayout->addWidget(sa);

	vw = new GLMapView(this);
	sa->setWidget( vw );
	sa->setWidgetResizable( true );

	setCentralWidget(centralWidget);

	connect( pButtonOpen, SIGNAL( clicked() ), this, SLOT( onMapOpen() ) );
	connect( pButtonGenerate, SIGNAL( clicked()), this, SLOT(onMapCreate()) );
	connect( pButtonFind, SIGNAL( clicked() ), this, SLOT( onFindPath() ) );
}

findPath3D::~findPath3D()
{
	//delete vw;
}


void findPath3D::onMapOpen()
{
	QString str;
    m_filePath = QFileDialog::getOpenFileName( this, tr("Open MAP"),
                                               "",   tr("MAP (*.map)") );
	if(!m_filePath.isEmpty())
		m_label->setText( m_filePath );
}

void findPath3D::onFindPath()
{
	vw->removeCheckPoints();
	Vector3D begin, end;
	
	if( vw->getPoints( begin, end ) )
	{
		std::list<Vector3D> lVecs;
		if( scn->FindPath( lVecs, begin, end ) )
		{
			for( auto it = lVecs.begin(); it != lVecs.end(); it++ )
				vw->AddCheckPoint ( *it );
		}
	}

}

void findPath3D::onMapCreate()
{
	try
	{
		QString str = m_lineEdit->text();
		float h = str.toFloat();

		HeightMap hmap;
 
	#ifdef _WIN32
		std::wstring filePath((wchar_t*)m_filePath.unicode());
		readMap(filePath.c_str(), hmap);
	#else
		std::string filePath( (const char*)m_filePath.toLocal8Bit().data() );
		readMap(filePath.c_str(), hmap);
	#endif
  
		scn = new Scene( h, hmap );
		
		vw->RemoveAll();

		for( auto it = scn->objects.begin(); it != scn->objects.end(); it++ )
		  vw->AddObject( *it );
		for( auto it = scn->obstacles.begin(); it != scn->obstacles.end(); it++ )
		  vw->AddObstacle( *it );
		
		vw->AddWaterObject( scn->waterMesh );
		vw->AddWaterObstacle( scn->waterObstacle );
		vw->StartRender();
	}
	catch (std::exception &_e)
	{
		std::cout << "caught exception: " << _e.what() << std::endl;
	}
	catch (...)
	{
		std::cout << "Unknown exception" << std::endl;
	}
}
