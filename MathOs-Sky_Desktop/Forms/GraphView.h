#pragma once
#include "GraphGeometry.h"
using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace MathOsSky {
// A native drawing surface. No graph mutations or TSP calculations occur here.
ref class GraphView sealed : Panel {
    array<String^>^ names;
    array<bool,2>^ edges;
    array<int>^ route;
    array<PointF>^ points;
    array<RectangleF>^ labels;
    int origin, selected, step, focusedNode, dragSource;
    double fraction;
    float scale;
    PointF pointer;
    bool dragging;
    int HitNode(PointF point);
    void ActivateNode(int node);
    void InspectEdge(PointF point);
    PointF LogicalPoint(System::Drawing::Point point);
    void DrawConnections(Graphics^ graphics);
    void DrawNodes(Graphics^ graphics);
    void DrawPlane(Graphics^ graphics);
public:
    event Action<int,int>^ PairSelected;
    event Action<int>^ NodeSelected;
    property bool Editable;
    GraphView();
    void SetGraph(array<String^>^ nodeNames, array<bool,2>^ connections, int start);
    void SetRoute(array<int>^ itinerary);
    void SetFrame(int segment, double progress);
protected:
    virtual void OnMouseDown(MouseEventArgs^ e) override;
    virtual void OnMouseMove(MouseEventArgs^ e) override;
    virtual void OnMouseUp(MouseEventArgs^ e) override;
    virtual void OnMouseCaptureChanged(EventArgs^ e) override;
    virtual bool IsInputKey(Keys keyData) override;
    virtual void OnKeyDown(KeyEventArgs^ e) override;
    virtual void OnPaint(PaintEventArgs^ e) override;
    virtual void OnGotFocus(EventArgs^ e) override;
    virtual void OnLostFocus(EventArgs^ e) override;
};
}
