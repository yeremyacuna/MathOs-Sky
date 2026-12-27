#include "GraphView.h"
#include "../Resources/RoutePlane.h"
namespace MathOsSky {
GraphView::GraphView() : origin(-1), selected(-1), step(-1), focusedNode(0),
    dragSource(-1), fraction(0), scale(1), dragging(false) {
    DoubleBuffered = true;
    ResizeRedraw = true;
    BackColor = System::Drawing::Color::FromArgb(249, 251, 254);
    SetStyle(System::Windows::Forms::ControlStyles::Selectable, true);
    TabStop = true;
    AccessibleName = L"Destinos y conexiones";
    AccessibleDescription = L"Flechas para explorar destinos, Enter o espacio para elegir, Escape para cancelar.";
}

void GraphView::SetGraph(array<String^>^ nodeNames, array<bool,2>^ connections, int start) {
    names = nodeNames;
    edges = connections;
    origin = start;
    selected = -1;
    focusedNode = start >= 0 ? start : 0;
    points = nullptr;
    labels = nullptr;
    SetRoute(nullptr);
}

void GraphView::SetRoute(array<int>^ itinerary) {
    route = itinerary;
    step = -1;
    fraction = 0;
    Invalidate();
}

void GraphView::SetFrame(int segment, double progress) {
    step = segment;
    fraction = progress;
    Invalidate();
}

PointF GraphView::LogicalPoint(System::Drawing::Point point) {
    return PointF(point.X / scale, point.Y / scale);
}

int GraphView::HitNode(PointF point) {
    if (points == nullptr) return -1;
    for (int i = 0; i < points->Length; ++i) {
        const float dx = point.X - points[i].X, dy = point.Y - points[i].Y;
        if (dx*dx + dy*dy <= 25.0f*25.0f || labels[i].Contains(point)) return i;
    }
    return -1;
}

void GraphView::ActivateNode(int node) {
    focusedNode = node;
    NodeSelected(node);
    if (Editable) {
        if (selected >= 0 && selected != node) {
            int first = selected;
            selected = -1;
            PairSelected(first, node);
        } else {
            selected = node;
        }
    }
    Invalidate();
}

void GraphView::InspectEdge(PointF point) {
    if (points == nullptr) return;
    double closest = 9.0;
    int first = -1, second = -1;
    for (int a = 0; a < points->Length; ++a) {
        for (int b = a+1; b < points->Length; ++b) {
            bool visible = edges[a,b];
            if (route != nullptr) {
                for (int k = 0; k+1 < route->Length; ++k) {
                    if ((route[k]==a && route[k+1]==b) || (route[k]==b && route[k+1]==a))
                        visible = true;
                }
            }
            if (!visible) continue;
            auto distance = GraphGeometry::distanceToSegment({point.X,point.Y},
                {points[a].X,points[a].Y}, {points[b].X,points[b].Y});
            if (distance < closest) { closest = distance; first = a; second = b; }
        }
    }
    if (first >= 0) { selected = -1; PairSelected(first, second); Invalidate(); }
}

void GraphView::OnMouseDown(MouseEventArgs^ e) {
    Panel::OnMouseDown(e);
    if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
    Focus();
    pointer = LogicalPoint(e->Location);
    dragSource = HitNode(pointer);
    dragging = false;
    if (Editable && dragSource >= 0) Capture = true;
}

void GraphView::OnMouseMove(MouseEventArgs^ e) {
    Panel::OnMouseMove(e);
    if (!Editable || dragSource < 0 || !Capture || points == nullptr) return;
    pointer = LogicalPoint(e->Location);
    auto center = points[dragSource];
    if (Math::Abs(pointer.X-center.X) + Math::Abs(pointer.Y-center.Y) > 26) dragging = true;
    if (dragging) Invalidate();
}

void GraphView::OnMouseUp(MouseEventArgs^ e) {
    if (e->Button != System::Windows::Forms::MouseButtons::Left) { Panel::OnMouseUp(e); return; }
    int source = dragSource;
    bool wasDragging = dragging;
    int target = HitNode(LogicalPoint(e->Location));
    dragSource = -1;
    dragging = false;
    Capture = false;
    Panel::OnMouseUp(e);
    if (wasDragging && Editable) {
        selected = -1;
        if (source >= 0 && target >= 0 && source != target) PairSelected(source, target);
    } else if (target >= 0) {
        ActivateNode(target);
    } else {
        InspectEdge(LogicalPoint(e->Location));
    }
    Invalidate();
}

void GraphView::OnMouseCaptureChanged(EventArgs^ e) {
    Panel::OnMouseCaptureChanged(e);
    if (!Capture) { dragging = false; dragSource = -1; Invalidate(); }
}

bool GraphView::IsInputKey(Keys keyData) {
    Keys key = keyData & System::Windows::Forms::Keys::KeyCode;
    return key == System::Windows::Forms::Keys::Left || key == System::Windows::Forms::Keys::Right ||
        key == System::Windows::Forms::Keys::Up || key == System::Windows::Forms::Keys::Down ||
        key == System::Windows::Forms::Keys::Enter || key == System::Windows::Forms::Keys::Space ||
        key == System::Windows::Forms::Keys::Escape || Panel::IsInputKey(keyData);
}

void GraphView::OnKeyDown(KeyEventArgs^ e) {
    Panel::OnKeyDown(e);
    if (names == nullptr || names->Length == 0) return;
    int n = names->Length;
    switch (e->KeyCode) {
    case System::Windows::Forms::Keys::Left:
    case System::Windows::Forms::Keys::Up: focusedNode = (focusedNode+n-1)%n; break;
    case System::Windows::Forms::Keys::Right:
    case System::Windows::Forms::Keys::Down: focusedNode = (focusedNode+1)%n; break;
    case System::Windows::Forms::Keys::Enter:
    case System::Windows::Forms::Keys::Space: ActivateNode(focusedNode); break;
    case System::Windows::Forms::Keys::Escape:
        selected = -1; dragSource = -1; dragging = false; Capture = false; break;
    default: return;
    }
    e->Handled = true;
    e->SuppressKeyPress = true;
    Invalidate();
}

void GraphView::OnGotFocus(EventArgs^ e) { Panel::OnGotFocus(e); Invalidate(); }
void GraphView::OnLostFocus(EventArgs^ e) { Panel::OnLostFocus(e); selected = -1; Invalidate(); }

void GraphView::DrawConnections(Graphics^ graphics) {
    auto edgePen = gcnew Pen(route == nullptr ? System::Drawing::Color::FromArgb(100,116,139) : System::Drawing::Color::FromArgb(60,100,116,139), 1.6f);
    for (int a = 0; a < points->Length; ++a)
        for (int b = a+1; b < points->Length; ++b)
            if (edges[a,b]) graphics->DrawLine(edgePen, points[a], points[b]);
    delete edgePen;
    if (route != nullptr) {
        for (int k = 0; k+1 < route->Length; ++k) {
            int a = route[k], b = route[k+1];
            bool exists = edges[a,b];
            bool done = k < step || (k == step && fraction >= 1);
            bool active = k == step && exists && !done;
            auto color = !exists ? System::Drawing::Color::FromArgb(180,83,9) : done ? System::Drawing::Color::FromArgb(19,122,80) : System::Drawing::Color::FromArgb(29,78,216);
            auto pen = gcnew Pen(color, active ? 5.0f : 3.0f);
            if (!exists || (!active && !done && step >= 0)) pen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
            graphics->DrawLine(pen, points[a], points[b]);
            delete pen;
        }
    }
    if (dragging && dragSource >= 0) {
        auto preview = gcnew Pen(System::Drawing::Color::FromArgb(29,78,216), 2.0f);
        preview->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
        graphics->DrawLine(preview, points[dragSource], pointer);
        delete preview;
    }
}

void GraphView::DrawNodes(Graphics^ graphics) {
    auto ink = gcnew SolidBrush(System::Drawing::Color::FromArgb(23,43,69));
    auto numberBrush = gcnew SolidBrush(System::Drawing::Color::FromArgb(29,78,216));
    auto format = gcnew StringFormat();
    format->Alignment = System::Drawing::StringAlignment::Center;
    format->LineAlignment = System::Drawing::StringAlignment::Center;
    format->Trimming = System::Drawing::StringTrimming::EllipsisWord;
    // Use logical font size because the graphics transform already accounts for DPI.
    auto nodeFont = gcnew System::Drawing::Font(L"Segoe UI", 12.0f, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Pixel);
    auto labelFont = gcnew System::Drawing::Font(L"Segoe UI", 13.0f, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel);
    for (int i = 0; i < points->Length; ++i) {
        auto p = points[i];
        RectangleF circle(p.X-17.0f,p.Y-17.0f,34.0f,34.0f);
        bool highlighted = i == selected || i == dragSource || (Focused && focusedNode == i);
        auto borderPen = gcnew Pen(highlighted ? System::Drawing::Color::FromArgb(29,78,216) : System::Drawing::Color::FromArgb(73,111,159), highlighted ? 3.0f : 2.0f);
        graphics->FillEllipse(Brushes::White, System::Drawing::RectangleF(circle.X,circle.Y,circle.Width,circle.Height));
        graphics->DrawEllipse(borderPen, System::Drawing::RectangleF(circle.X,circle.Y,circle.Width,circle.Height));
        if (i == origin) {
            borderPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
            graphics->DrawEllipse(borderPen, System::Drawing::RectangleF(p.X-23.0f,p.Y-23.0f,46.0f,46.0f));
        }
        delete borderPen;
        int number = i+1;
        if (route != nullptr) {
            for (int k = 0; k < route->Length; ++k) if (route[k] == i) { number = k+1; break; }
        }
        graphics->DrawString(number.ToString(), nodeFont, numberBrush, circle, format);
        auto box = labels[i];
        format->Alignment = p.X > Width/scale/2+20 ? System::Drawing::StringAlignment::Near :
            p.X < Width/scale/2-20 ? System::Drawing::StringAlignment::Far : System::Drawing::StringAlignment::Center;
        graphics->DrawString(names[i], labelFont, ink, box, format);
        format->Alignment = System::Drawing::StringAlignment::Center;
    }
    delete labelFont; delete nodeFont; delete format; delete numberBrush; delete ink;
}

void GraphView::DrawPlane(Graphics^ graphics) {
    if (route == nullptr || step < 0 || step+1 >= route->Length) return;
    auto a = points[route[step]], b = points[route[step+1]];
    // A blocked leg stays at its origin; never fly through a missing connection.
    auto pose = GraphGeometry::pose({a.X,a.Y}, {b.X,b.Y}, edges[route[step],route[step+1]] ? fraction : 0.0);
    auto saved = graphics->Save();
    graphics->TranslateTransform(static_cast<float>(pose.position.x), static_cast<float>(pose.position.y));
    graphics->RotateTransform(static_cast<float>(pose.angle));
    auto polygon = gcnew array<PointF>(static_cast<int>(sizeof(RoutePlane::outline)/sizeof(RoutePlane::outline[0])));
    for (int i = 0; i < polygon->Length; ++i)
        polygon[i] = PointF(static_cast<float>(RoutePlane::outline[i].x), static_cast<float>(RoutePlane::outline[i].y));
    auto fill = gcnew SolidBrush(System::Drawing::Color::FromArgb(20,45,78));
    auto strokePen = gcnew Pen(System::Drawing::Color::White, 2.0f);
    strokePen->LineJoin = System::Drawing::Drawing2D::LineJoin::Round;
    graphics->FillPolygon(fill, polygon);
    graphics->DrawPolygon(strokePen, polygon);
    delete strokePen; delete fill;
    graphics->Restore(saved);
}

void GraphView::OnPaint(PaintEventArgs^ e) {
    Panel::OnPaint(e);
    if (names == nullptr || names->Length == 0) {
        TextRenderer::DrawText(e->Graphics, L"Crea un escenario para visualizar el grafo", Font,
            ClientRectangle, System::Drawing::Color::FromArgb(82,97,117), TextFormatFlags::HorizontalCenter |
            TextFormatFlags::VerticalCenter | TextFormatFlags::WordBreak);
        return;
    }
    if (ClientSize.Width <= 0 || ClientSize.Height <= 0) return;
    auto graphics = e->Graphics;
    auto saved = graphics->Save();
    // During transient layout/resizing, keep logical geometry within tested bounds.
    // The adaptive host normally supplies the full logical minimum, without shrinking.
    scale = std::min(graphics->DpiX / 96.0f,
        std::min(ClientSize.Width / 430.0f, ClientSize.Height / 390.0f));
    graphics->ScaleTransform(scale, scale);
    graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
    auto layout = GraphGeometry::layout(names->Length, ClientSize.Width/scale, ClientSize.Height/scale);
    points = gcnew array<PointF>(names->Length);
    labels = gcnew array<RectangleF>(names->Length);
    for (int i = 0; i < names->Length; ++i) {
        auto node = layout[i];
        points[i] = PointF(static_cast<float>(node.center.x),static_cast<float>(node.center.y));
        labels[i] = RectangleF(static_cast<float>(node.label.x),static_cast<float>(node.label.y),
            static_cast<float>(node.label.width),static_cast<float>(node.label.height));
    }
    DrawConnections(graphics);
    DrawNodes(graphics);
    DrawPlane(graphics);
    graphics->Restore(saved);
}
}
