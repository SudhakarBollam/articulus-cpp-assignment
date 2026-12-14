
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

// Stores information about one grid point
struct GridPoint
{
    int x;
    int y;
    bool selected;
};

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    std::vector<GridPoint> gridPoints;

    // Circle drawing state
    bool isDragging;
    bool hasCircle;

    int circleCenterX;
    int circleCenterY;
    int circleRadius;

    // Inner and outer circle radii
    int innerRadius;
    int outerRadius;
    // Problem 2: Best-fit circle
    int currentMode;  // 1 = Problem 1, 2 = Problem 2

    bool hasBestFitCircle;

    double bestFitCenterX;
    double bestFitCenterY;
    double bestFitRadius;
    // Problem 3: Best-fit ellipse
    bool hasBestFitEllipse;

    double ellipseCenterX;
    double ellipseCenterY;

    double ellipseMajorAxis;
    double ellipseMinorAxis;

    double ellipseRotation;

    // Calculate the best-fit circle
    bool calculateBestFitCircle();
    bool calculateBestFitEllipse();
};

#endif // MyCanvas_h
