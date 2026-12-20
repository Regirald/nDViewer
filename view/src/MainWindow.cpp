#include <QCheckBox>
#include <QHBoxLayout>
#include <QMatrix4x4>
#include <QPushButton>
#include <cmath>

#include "MainWindow.h"
#include "model/GeometryFromTopology.h"
#include "logic/GenerateRegularPolytope.h"

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent)
{
	QWidget* central = new QWidget(this);
	auto* hLayout = new QHBoxLayout(central);

	m_viewer = new Viewer(central);
	m_paramsWidget = new ParamsWidget(central);

	hLayout->addWidget(m_viewer, 1);
	hLayout->addWidget(m_paramsWidget);
	central->setLayout(hLayout);
	setCentralWidget(central);

	m_currentPolytope = std::make_unique<AbstractPolytopeGeometry>();
	m_viewer->setPolytope(m_currentPolytope.get());

	connect(m_paramsWidget->generateButton(), &QPushButton::clicked, this, [this]() {
		onGenerate(m_paramsWidget->valueA(), m_paramsWidget->valueB(), m_paramsWidget->valueC());
	});
	connect(m_paramsWidget->shadedCheckBox(), &QCheckBox::toggled, this, &MainWindow::onShadedToggled);
	connect(m_viewer, &Viewer::fourDRotationDragged, this, &MainWindow::onRotationDragged);
}

void MainWindow::onGenerate(int a, int b, int c)
{
	std::vector<int> schlafli = { a, b, c };
	m_currentPolytope.reset(RegularPolytopeGenerator::generateRegularPolytope(schlafli));
	m_viewer->setPolytope(m_currentPolytope.get());
	m_viewer->update();
}

void MainWindow::onShadedToggled(bool enabled)
{
	m_viewer->setFullShaded(enabled);
	m_viewer->update();
}


void MainWindow::onRotationDragged(int deltaX, int deltaY)
{

	constexpr float sensitivity = 0.01f;
	const float horizontalAngle = deltaX * sensitivity;
	const float verticalAngle = deltaY * sensitivity;
	QMatrix4x4 incrementalRotation;
	incrementalRotation.setToIdentity();

	const float horizontalCosine = std::cos(horizontalAngle);
	const float horizontalSine = std::sin(horizontalAngle);
	incrementalRotation(2, 2) = horizontalCosine;
	incrementalRotation(2, 3) = -horizontalSine;
	incrementalRotation(3, 2) = horizontalSine;
	incrementalRotation(3, 3) = horizontalCosine;

	QMatrix4x4 verticalRotation;
	verticalRotation.setToIdentity();
	const float verticalCosine = std::cos(verticalAngle);
	const float verticalSine = std::sin(verticalAngle);
	verticalRotation(1, 1) = verticalCosine;
	verticalRotation(1, 3) = -verticalSine;
	verticalRotation(3, 1) = verticalSine;
	verticalRotation(3, 3) = verticalCosine;

	m_rotation = verticalRotation * incrementalRotation * m_rotation;
	m_viewer->setRotationMatrix(m_rotation);
}
