#pragma once

// screen dimensions
#define WW 1920
#define HH 1080
#define SCALE 1.0 / (WW/2.0)
#define THK 0.255

// a dead simple two dimensional turtle
class T2
{
public:
    double x,y,a;
    std::shared_ptr<LineSegmentsNode> lines;
    glm::vec4 color;
    double thk;
    double ar; // aspect ratio
    bool pendown;

    T2(std::shared_ptr<T2> srct)
    {
        x=srct->x;
        y=srct->y;
        a=srct->a;
        lines=srct->lines;
        color=srct->color;
        thk=srct->thk;
        ar=srct->ar;
        pendown=srct->pendown;
    }

    T2() { initset(); }

    void init(auto lns)
    {
        lines=lns;
    }

    void setr(float rr) { color.r = glm::clamp(rr/255.0, 0.0, 1.0); }
    void setg(float gg) { color.g = glm::clamp(gg/255.0, 0.0, 1.0); }
    void setb(float bb) { color.b = glm::clamp(bb/255.0, 0.0, 1.0); }

    void initset()
    {
        x=0.0;
        y=0.0;
        a=90.0; // points up by default

        color=glm::vec4 { 1.0f, 1.0f, 1.0f, 1.0f };
        thk=THK;
        ar=(double)WW / (double)HH;
        pendown=true;
    }

    void reset()
    {
        lines->clear_segments();
        initset();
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
                { .position = { SCALE*x/ar, SCALE*y, 0.0f }, .color = color, .thickness = thk },
                { .position = { SCALE*x2/ar, SCALE*y2, 0.0f }, .color = color, .thickness = thk }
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
