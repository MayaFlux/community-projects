#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "MayaFlux/Kinesis/Geometry2D.hpp"

// screen dimensions
#define WW 1600
#define HH 900
#define K 1.0 / (WW)
#define THK 0.25

// a dead simple two dimensional turtle
class T2
{
public:
    double x,y,a;
    std::shared_ptr<LineSegmentsNode> lines;
    std::shared_ptr<GeometryBuffer> buffer;
    glm::vec4 color;
    double thk;
    double ar; // aspect ratio
    bool pendown;

    T2(auto wnd)
    {
        x=0.0;
        y=0.0;
        a=90.0; // points up by default

        color=glm::vec4 { 0.96f, 1.0f, 1.0f, 1.0F };
        thk=THK;
        ar=(double)WW / (double)HH;
        pendown=true;

        // mayaflux setup magic
        lines=vega.LineSegmentsNode(4096) | Graphics;
        buffer = vega.GeometryBuffer(lines) | Graphics;
        buffer->setup_rendering({ .target_window = wnd, .topology = Portal::Graphics::PrimitiveTopology::LINE_LIST });
    }

    void fd(double r)
    {
        float x2=x+r*std::cos(glm::radians(a));
        float y2=y+r*std::sin(glm::radians(a));

        if(pendown)
        {
            // multiply by scale to get normalized device co-ordinates
            // because we don't want to write stuff like fd 0.25 etc.
            // divide x by aspect ratio to prevent stretching on rectangular displays
            lines->add_line(
                { .position = { K*x/ar, K*y, 0.0f }, .color = color, .thickness = thk },
                { .position = { K*x2/ar, K*y2, 0.0f }, .color = color, .thickness = thk }
            );
        }

        x=x2;
        y=y2;
    }

    void bk(double r)
    {
        fd(-r);
    }

    void lt(double phi)
    {
        a+=phi;
    }

    void rt(double phi)
    {
        lt(-phi);
    }

    void pu() { pendown=false; }
    void pd() { pendown=true; }
};

void settings()
{}

void compose()
{
    auto window = create_window({ "LOGO - MayaFlux style", WW, HH });
    window->show();

    // initialize turtle
    T2 z(window);

    // exhibit LOGO skills here
    z.lt(45);
    for(int i=1;i<=30;i++)
    {
        z.fd(40*i);
        z.lt(90);
    }

    // press ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() { MayaFlux::Unblock(); });
}
