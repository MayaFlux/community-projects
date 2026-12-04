// screen dimensions
#define WW 1600
#define HH 900
#define K 1.0 / (WW)
#define THK 0.22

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
    bool warp;

    void init(auto wnd)
    {
        // mayaflux setup magic
        lines=vega.LineSegmentsNode(4096) | Graphics;
        buffer = vega.GeometryBuffer(lines) | Graphics;
        buffer->setup_rendering({ .target_window = wnd, .topology = Portal::Graphics::PrimitiveTopology::LINE_LIST });
    }

    void initset()
    {
        x=0.0;
        y=0.0;
        a=90.0; // points up by default

        color=glm::vec4 { 1.0f, 1.0f, 1.0f, 1.0f };
        thk=THK;
        ar=(double)WW / (double)HH;
        pendown=true;
        warp=false;
    }

    void reset()
    {
        lines->clear();
        initset();
    }

    T2()
    {
        initset();
    }

    void fd(double r)
    {
        float x2=x+r*std::cos(glm::radians(a));
        float y2=y+r*std::sin(glm::radians(a));

        if(x2>WW*ar)  { warp=true; x2=-WW*ar; }
        if(x2<-WW*ar) { warp=true; x2=WW*ar; }
        if(y2>WW)     { warp=true; y2=-WW; }
        if(y2<-WW)    { warp=true; y2=WW; }

        if(pendown && !warp)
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
        warp=false;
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
