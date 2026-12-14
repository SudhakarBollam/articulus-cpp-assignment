
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <limits>
#include <algorithm>
// Solves a 5x5 linear system using Gaussian elimination
// with partial pivoting.
static bool solveLinearSystem5(double matrix[5][6], double result[5])
{
    for (int i = 0; i < 5; i++)
    {
        int pivot = i;

        // Find the row with the largest pivot
        for (int j = i + 1; j < 5; j++)
        {
            if (fabs(matrix[j][i]) > fabs(matrix[pivot][i]))
                pivot = j;
        }

        // Reject a singular or nearly singular system
        if (fabs(matrix[pivot][i]) < 1e-12)
            return false;

        // Swap rows
        for (int k = i; k < 6; k++)
        {
            double temp = matrix[i][k];
            matrix[i][k] = matrix[pivot][k];
            matrix[pivot][k] = temp;
        }

        // Eliminate entries below the pivot
        for (int j = i + 1; j < 5; j++)
        {
            double factor = matrix[j][i] / matrix[i][i];

            for (int k = i; k < 6; k++)
                matrix[j][k] -= factor * matrix[i][k];
        }
    }

    // Back substitution
    for (int i = 4; i >= 0; i--)
    {
        result[i] = matrix[i][5];

        for (int j = i + 1; j < 5; j++)
            result[i] -= matrix[i][j] * result[j];

        result[i] /= matrix[i][i];
    }

    return true;
}
MyCanvas::MyCanvas()
    : isDragging(false),
    hasCircle(false),
    circleCenterX(0),
    circleCenterY(0),
    circleRadius(0),
    innerRadius(0),
    outerRadius(0),
    currentMode(1),
    hasBestFitCircle(false),
    bestFitCenterX(0),
    bestFitCenterY(0),
    bestFitRadius(0),
    hasBestFitEllipse(false),
    ellipseCenterX(0),
    ellipseCenterY(0),
    ellipseMajorAxis(0),
    ellipseMinorAxis(0),
    ellipseRotation(0)
{
}

MyCanvas::~MyCanvas()
{
}



void MyCanvas::display()
{
    // Clear the canvas
    clear();

    const int gridSize = 20;

    // Generate grid points only once
    if (gridPoints.empty())
    {
        const int spacingX = _width / (gridSize + 1);
        const int spacingY = _height / (gridSize + 1);

        for (int row = 0; row < gridSize; row++)
        {
            for (int col = 0; col < gridSize; col++)
            {
                GridPoint point;

                point.x = (col + 1) * spacingX;
                point.y = (row + 1) * spacingY;
                point.selected = false;

                gridPoints.push_back(point);
            }
        }
    }

    // Draw all stored grid points
    // Draw all stored grid points
    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        if (gridPoints[i].selected)
        {
            // Blue color for selected points
            drawPoint(
                gridPoints[i].x,
                gridPoints[i].y,
                0, 0, 255
            );
        }
        else
        {
            // Gray color for unselected points
            drawPoint(
                gridPoints[i].x,
                gridPoints[i].y,
                127, 127, 127
            );
        }
    }
    // Draw original circle while dragging or after completion
    if (isDragging || hasCircle)
    {
        // Original user-specified circle: thick blue
        glLineWidth(3.0f);

        drawCircle(
            circleCenterX,
            circleCenterY,
            circleRadius,
            0, 0, 255
        );

        // Inner and outer circles: thin red
        glLineWidth(1.3f);

        if (hasCircle)
        {
            drawCircle(
                circleCenterX,
                circleCenterY,
                innerRadius,
                255, 0, 0
            );

            drawCircle(
                circleCenterX,
                circleCenterY,
                outerRadius,
                255, 0, 0
            );
        }

        // Restore default line width
        glLineWidth(1.3f);
    }
    // Display best-fit circle in Problem 2
    if (currentMode == 2 && hasBestFitCircle)
    {
        glLineWidth(3.0f);

        drawCircle(
            static_cast<int>(bestFitCenterX + 0.5),
            static_cast<int>(bestFitCenterY + 0.5),
            static_cast<unsigned int>(bestFitRadius + 0.5),
            0, 0, 255
        );

        glLineWidth(1.3f);
    }
    // Draw best-fit ellipse
    if (currentMode == 2 && hasBestFitEllipse)
    {
        const int segments = 100;

        glLineWidth(2.0f);

        glBegin(GL_LINE_LOOP);
        glColor3ub(0, 180, 0);

        for (int i = 0; i < segments; i++)
        {
            double angle =
                2.0 * 3.14159265358979323846 * i / segments;

            double x = ellipseMajorAxis * cos(angle);
            double y = ellipseMinorAxis * sin(angle);

            // Rotate the ellipse
            double rotatedX =
                x * cos(ellipseRotation) -
                y * sin(ellipseRotation);

            double rotatedY =
                x * sin(ellipseRotation) +
                y * cos(ellipseRotation);

            // Convert to canvas coordinates
            double finalX = ellipseCenterX + rotatedX;
            double finalY = ellipseCenterY + rotatedY;

            glVertex2i(
                static_cast<int>(finalX + 0.5),
                _height - static_cast<int>(finalY + 0.5)
            );
        }

        glEnd();

        glLineWidth(1.3f);
    }

    // Display the result
    swapBuffers();
}





void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    // Problem 2: Select and deselect grid points
    if (currentMode == 2)
    {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            for (size_t i = 0; i < gridPoints.size(); i++)
            {
                int dx = x - gridPoints[i].x;
                int dy = y - gridPoints[i].y;

                // Check whether the click is near a grid point
                if (dx * dx + dy * dy <= 100)
                {
                    gridPoints[i].selected =
                        !gridPoints[i].selected;

                    hasBestFitCircle = false;
                    break;
                }
            }
        }

        refresh();
        return;
    }
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            // Start a new circle
            isDragging = true;
            hasCircle = false;

            circleCenterX = x;
            circleCenterY = y;
            circleRadius = 0;

            // Reset previous highlighted points
            for (size_t i = 0; i < gridPoints.size(); i++)
            {
                gridPoints[i].selected = false;
            }
        }
        else if (state == GLUT_UP && isDragging)
        {
            // Finish circle drawing
            isDragging = false;
            hasCircle = true;

            // Calculate grid spacing
            const double spacingX = static_cast<double>(_width) / 21.0;
            const double spacingY = static_cast<double>(_height) / 21.0;

            // Maximum distance allowed from circumference
            const double tolerance =
                std::min(spacingX, spacingY) / 2.0;

            double minRadius = std::numeric_limits<double>::max();
            double maxRadius = 0.0;

            int nearestIndex = -1;
            double nearestDifference =
                std::numeric_limits<double>::max();

            // Examine every grid point
            for (size_t i = 0; i < gridPoints.size(); i++)
            {
                double dx = gridPoints[i].x - circleCenterX;
                double dy = gridPoints[i].y - circleCenterY;

                // Distance from circle center to grid point
                double distance = sqrt(dx * dx + dy * dy);

                // Difference from original circle radius
                double difference =
                    fabs(distance - circleRadius);

                // Remember the closest point as a fallback
                if (difference < nearestDifference)
                {
                    nearestDifference = difference;
                    nearestIndex = static_cast<int>(i);
                }

                // Select points close to the circumference
                if (difference <= tolerance)
                {
                    gridPoints[i].selected = true;

                    if (distance < minRadius)
                        minRadius = distance;

                    if (distance > maxRadius)
                        maxRadius = distance;
                }
            }

            // Ensure at least one point is selected
            if (minRadius == std::numeric_limits<double>::max()
                && nearestIndex != -1)
            {
                gridPoints[nearestIndex].selected = true;

                double dx =
                    gridPoints[nearestIndex].x - circleCenterX;
                double dy =
                    gridPoints[nearestIndex].y - circleCenterY;

                minRadius = sqrt(dx * dx + dy * dy);
                maxRadius = minRadius;
            }

            // Store inner and outer radii
            if (minRadius != std::numeric_limits<double>::max())
            {
                innerRadius = static_cast<int>(minRadius + 0.5);
                outerRadius = static_cast<int>(maxRadius + 0.5);
            }
        }
    }

    refresh();
}


void MyCanvas::onMouseMotion(int x, int y)
{
    if (isDragging)
    {
        int dx = x - circleCenterX;
        int dy = y - circleCenterY;

        circleRadius = static_cast<int>(
            sqrt(static_cast<double>(dx * dx + dy * dy))
            );

        refresh();
    }
}


void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case '1':
        currentMode = 1;
        isDragging = false;
        hasCircle = false;
        hasBestFitCircle = false;
        hasBestFitEllipse = false;

        for (size_t i = 0; i < gridPoints.size(); i++)
            gridPoints[i].selected = false;
        break;

    case '2':
        currentMode = 2;
        isDragging = false;
        hasCircle = false;
        hasBestFitCircle = false;
        hasBestFitEllipse = false;

        for (size_t i = 0; i < gridPoints.size(); i++)
            gridPoints[i].selected = false;
        break;

    case 'g':
    case 'G':
        if (currentMode == 2)
        {
            hasBestFitEllipse = false;
            calculateBestFitCircle();
        }
        break;

    case 'e':
    case 'E':
        if (currentMode == 2)
        {
            hasBestFitCircle = false;
            calculateBestFitEllipse();
        }
        break;

    case 'c':
    case 'C':
        if (currentMode == 2)
        {
            for (size_t i = 0; i < gridPoints.size(); i++)
                gridPoints[i].selected = false;

            hasBestFitCircle = false;
            hasBestFitEllipse = false;
        }
        break;

    case 27:
        exit(0);
        break;
    }

    refresh();
}

bool MyCanvas::calculateBestFitCircle()
{
    hasBestFitCircle = false;
    double sumX = 0;
    double sumY = 0;
    double sumXX = 0;
    double sumYY = 0;
    double sumXY = 0;

    double sumQ = 0;
    double sumXQ = 0;
    double sumYQ = 0;

    int count = 0;

    // Collect information from selected points
    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        if (!gridPoints[i].selected)
            continue;

        double x = gridPoints[i].x;
        double y = gridPoints[i].y;

        double q = x * x + y * y;

        sumX += x;
        sumY += y;

        sumXX += x * x;
        sumYY += y * y;
        sumXY += x * y;

        sumQ += q;
        sumXQ += x * q;
        sumYQ += y * q;

        count++;
    }

    // At least three points are required
    if (count < 3)
    {
        std::cout << "Select at least 3 points."
            << std::endl;
        return false;
    }

    // Construct the 3x4 augmented matrix
    double matrix[3][4] =
    {
        { sumXX, sumXY, sumX, -sumXQ },
        { sumXY, sumYY, sumY, -sumYQ },
        { sumX,  sumY,  (double)count, -sumQ }
    };

    // Gaussian elimination with partial pivoting
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (fabs(matrix[j][i]) >
                fabs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        // Check for singular matrix
        if (fabs(matrix[pivot][i]) < 1e-10)
        {
            std::cout << "Cannot fit a unique circle."
                << std::endl;
            return false;
        }

        // Swap rows
        for (int k = i; k < 4; k++)
        {
            double temp = matrix[i][k];
            matrix[i][k] = matrix[pivot][k];
            matrix[pivot][k] = temp;
        }

        // Eliminate entries below pivot
        for (int j = i + 1; j < 3; j++)
        {
            double factor = matrix[j][i] / matrix[i][i];

            for (int k = i; k < 4; k++)
            {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }

    // Back substitution
    double result[3];

    for (int i = 2; i >= 0; i--)
    {
        result[i] = matrix[i][3];

        for (int j = i + 1; j < 3; j++)
        {
            result[i] -= matrix[i][j] * result[j];
        }

        result[i] /= matrix[i][i];
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];

    // Calculate circle center
    bestFitCenterX = -A / 2.0;
    bestFitCenterY = -B / 2.0;

    // Calculate radius
    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (radiusSquared < 0)
    {
        std::cout << "Invalid circle radius."
            << std::endl;
        return false;
    }

    bestFitRadius = sqrt(radiusSquared);

    hasBestFitCircle = true;

    std::cout << "Best-fit circle calculated!"
        << std::endl;

    std::cout << "Center: "
        << bestFitCenterX << ", "
        << bestFitCenterY << std::endl;

    std::cout << "Radius: "
        << bestFitRadius << std::endl;

    return true;
}
bool MyCanvas::calculateBestFitEllipse()
{
    hasBestFitEllipse = false;

    double meanX = 0.0;
    double meanY = 0.0;
    int count = 0;

    // Calculate the mean of selected points
    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        if (gridPoints[i].selected)
        {
            meanX += gridPoints[i].x;
            meanY += gridPoints[i].y;
            count++;
        }
    }

    if (count < 5)
    {
        std::cout << "Select at least 5 points for an ellipse."
            << std::endl;
        return false;
    }

    meanX /= count;
    meanY /= count;

    // Calculate coordinate normalization scale
    double scaleSquared = 0.0;

    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        if (!gridPoints[i].selected)
            continue;

        double dx = gridPoints[i].x - meanX;
        double dy = gridPoints[i].y - meanY;

        scaleSquared += dx * dx + dy * dy;
    }

    double scale = sqrt(scaleSquared / count);

    if (scale < 1e-10)
        return false;

    // Build normal equations for:
    // A*u*u + B*u*v + C*v*v + D*u + E*v = 1

    double matrix[5][6] = {};

    for (size_t i = 0; i < gridPoints.size(); i++)
    {
        if (!gridPoints[i].selected)
            continue;

        double u = (gridPoints[i].x - meanX) / scale;
        double v = (gridPoints[i].y - meanY) / scale;

        double features[5] =
        {
            u * u,
            u * v,
            v * v,
            u,
            v
        };

        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 5; col++)
                matrix[row][col] += features[row] * features[col];

            matrix[row][5] += features[row];
        }
    }

    double result[5];

    if (!solveLinearSystem5(matrix, result))
    {
        std::cout << "Cannot fit a unique ellipse." << std::endl;
        return false;
    }

    double A = result[0];
    double B = result[1];
    double C = result[2];
    double D = result[3];
    double E = result[4];

    // Check positive definiteness of the quadratic part
    double determinant = A * C - B * B / 4.0;

    if (A <= 1e-10 || determinant <= 1e-10)
    {
        std::cout << "Selected points do not form a valid ellipse."
            << std::endl;
        return false;
    }

    // Calculate ellipse center in normalized coordinates
    double centerU = (-C * D + B * E / 2.0) / (2.0 * determinant);
    double centerV = (B * D / 2.0 - A * E) / (2.0 * determinant);

    // Evaluate the conic equation at its center
    double centerValue =
        A * centerU * centerU +
        B * centerU * centerV +
        C * centerV * centerV +
        D * centerU +
        E * centerV - 1.0;

    if (centerValue >= -1e-10)
    {
        std::cout << "Invalid ellipse dimensions." << std::endl;
        return false;
    }

    // Calculate eigenvalues of the quadratic matrix
    double discriminant =
        sqrt((A - C) * (A - C) + B * B);

    double lambda1 = (A + C - discriminant) / 2.0;
    double lambda2 = (A + C + discriminant) / 2.0;

    if (lambda1 <= 1e-10 || lambda2 <= 1e-10)
        return false;

    // Calculate semi-major and semi-minor axes
    double major = scale * sqrt(-centerValue / lambda1);
    double minor = scale * sqrt(-centerValue / lambda2);

    // Major-axis orientation
    double angle =
        0.5 * atan2(B, A - C) + 1.5707963267948966;

    // Convert center back to canvas coordinates
    ellipseCenterX = meanX + scale * centerU;
    ellipseCenterY = meanY + scale * centerV;

    ellipseMajorAxis = major;
    ellipseMinorAxis = minor;
    ellipseRotation = angle;

    hasBestFitEllipse = true;

    std::cout << "Best-fit ellipse calculated!" << std::endl;
    std::cout << "Center: " << ellipseCenterX
        << ", " << ellipseCenterY << std::endl;
    std::cout << "Major axis: " << ellipseMajorAxis << std::endl;
    std::cout << "Minor axis: " << ellipseMinorAxis << std::endl;
    std::cout << "Rotation: " << ellipseRotation << std::endl;

    return true;
}