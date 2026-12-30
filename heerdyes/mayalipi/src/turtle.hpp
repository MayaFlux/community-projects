// screen dimensions
#define WW 1600
#define HH 900
#define SCALE 1.0 / (WW/2.0)
#define THK 0.257

// an almost dead simple two dimensional turtle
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
    std::vector<glm::vec3> stak;

    void init(auto wnd)
    {
        // mayaflux setup magic
        lines=vega.LineSegmentsNode(4096) | Graphics;
        buffer = vega.GeometryBuffer(lines) | Graphics;
        buffer->setup_rendering({
            .target_window = wnd,
            .topology = Portal::Graphics::PrimitiveTopology::LINE_LIST
        });
    }

    void thickness(double tk) { thk=tk; }

    void setxya(glm::vec3 pos)
    {
        x=pos.x;
        y=pos.y;
        a=pos.z;
    }

    glm::vec3 getxya()
    {
        return {x,y,a};
    }

    void push()
    {
        stak.push_back({x,y,a});
    }

    void pop()
    {
        glm::vec3 old=stak[stak.size()-1];
        stak.pop_back();
        x=old.x;
        y=old.y;
        a=old.z;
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
    }

    void reset()
    {
        lines->clear_segments();
        stak.clear();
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
