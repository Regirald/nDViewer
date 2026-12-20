#pragma once

#include <string>

#include <QOpenGLWidget>
#include <QTimer>
#include <QKeyEvent>

#include "Camera/Camera.h"
#include "Renderer/RenderingManager.h"

class Viewer : public QOpenGLWidget
{
    Q_OBJECT
public:
    explicit Viewer(QWidget* parent = nullptr);

    template <size_t Dim>
    inline void setMesh(Mesh<Dim>* mesh)
    {
        renderingManager.setMesh(mesh);
    }

    template <size_t Dim>
    inline void setImplicitFunction(std::shared_ptr<ImplicitFunction<Dim>> implicitFunction)
    {
        renderingManager.setImplicitFunction(implicitFunction);
    }

signals:
    void fourDRotationDragged(int deltaX, int deltaY);

public slots:
    inline void setPolytope(AbstractPolytopeGeometry* polytope)
    {
        makeCurrent();

        renderingManager.setPolytope(polytope);

        update();

        doneCurrent();
    }

	// Toggle full shaded faces rendering (true) or cheaper vertices/edges only (false)
	inline void setFullShaded(bool enabled)
	{
		renderingManager.context().fullShadedRendering = enabled;

		PolytopeRendererProxy* polytopeRenderer = dynamic_cast<PolytopeRendererProxy*>(renderingManager.getPolytopeRenderer()->get());
		if (polytopeRenderer && polytopeRenderer->m_polytopeRenderer)
			polytopeRenderer->m_polytopeRenderer->m_initialized = false;

	}

	inline void setRotationMatrix(const QMatrix4x4& rotation)
	{
		renderingManager.context().rotation = rotation;
		update();
	}

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    void updateCameraFromOrbit();
    void setYawPitchFromInitialPosition();
    void captureHighRes();

    // Simple track of mouse dragging for rotation.
    ndv::Camera m_camera;

    bool m_leftDown = false;
    bool m_rightDown = false;
    bool m_middleDown = false;
    int  m_lastX    = 0;
    int  m_lastY    = 0;
    float m_yaw     = 0.0f;
    float m_pitch   = 0.0f;
    float m_zoom    = 1.0f;
    float m_baseDistance = 3.0f;
    bool m_showDebugOverlay = false;


    RenderingManager renderingManager;

    QTimer m_updateTimer;

    // Cached frames-per-second counter for on-screen display.
    float m_fps = 0.0f;
};