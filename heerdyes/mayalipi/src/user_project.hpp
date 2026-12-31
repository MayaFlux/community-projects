#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"
#include "fontext.hpp"

void settings() {}

// globals
std::shared_ptr<Core::Window> window;
std::vector<std::shared_ptr<PathGeneratorNode>> nds;
std::vector<std::shared_ptr<PathGeneratorNode>> xts;

T2 z; // text display turtle
FT f; // the turtletype "font"
T2 l; // log turtle
FT g; // log turtletype

glm::vec3 p;
glm::vec4 c(1.0,1.0,1.0,1.0);
glm::vec4 cx(0.3,1.0,1.0,1.0);
glm::vec3 cpos(-0.9f,0.84f,0.f);
glm::vec3 rpos(-0.9f,0.84f,0.f);
double d=0.007;
double mouseX, mouseY;

float thk=0.38f;
float icd=0.10;
float ird=-0.18;
float jmp=0.06;

int brushState=0; // 0 -> brush not stroking, 1 -> brush stroking

void addskel(double xx, double yy)
{
    auto path = vega.PathGeneratorNode(Kinesis::InterpolationMode::LINEAR, 32, 64) | Graphics;
    auto geom = vega.GeometryBuffer(path) | Graphics;
    geom->setup_rendering({
        .target_window = window,
        .topology = Portal::Graphics::PrimitiveTopology::LINE_STRIP
    });

    // rhombus type highlight
    glm::vec3 p1(xx+d,yy,0.0);
    glm::vec3 p2(xx,yy+d,0.0);
    glm::vec3 p3(xx-d,yy,0.0);
    glm::vec3 p4(xx,yy-d,0.0);
    double xt=0.24;
    path->add_control_point({ p1, cx, xt });
    path->add_control_point({ p2, cx, xt });
    path->add_control_point({ p3, cx, xt });
    path->add_control_point({ p4, cx, xt });
    path->add_control_point({ p1, cx, xt });
    xts.push_back(path);
}

void rmskel()
{
    for(auto &pt : xts)
        pt->clear_path();
    xts.clear();
}

void rmpath()
{
    for(auto &nd : nds)
        nd->clear_path();
    nds.clear();
}

void addpath()
{
    auto path = vega.PathGeneratorNode(Kinesis::InterpolationMode::COSINE, 16, 64) | Graphics;
    /* experiment with below InterpolationModes
     *  LINEAR,
     *  CATMULL_ROM,
     *  CUBIC_HERMITE,
     *  CUBIC_BEZIER,
     *  QUADRATIC_BEZIER,
     *  BSPLINE,
     *  COSINE,
     *  RADIAL_FAN_CUBIC,
     */

    auto geom = vega.GeometryBuffer(path) | Graphics;
    geom->setup_rendering({
        .target_window = window,
        .topology = Portal::Graphics::PrimitiveTopology::LINE_STRIP
    });
    nds.push_back(path);
}

void tlog(std::string msg)
{
    g.enter();
    for(auto &c : msg)
    {
        g.feedc(c);
    }
}

void initlog()
{
    l.init(window); // log turtle
    l.pu(); // move turtle to top left
        l.lt(90); l.fd(1360); l.rt(90); l.fd(750);
    l.pd();
    g.init(&l,28.0); // turtle font init
    g.thicken(0.28);
}

void initsh()
{
    z.init(window); // typewriter turtle
    z.pu(); // move turtle to bottom left
        z.lt(90); z.fd(1360); z.lt(90); z.fd(750); z.rt(180);
    z.pd();
    f.init(&z,64.0); // turtle font init
}

inline double r3(double v) { return std::round(v * 1000.0) / 1000.0; }

void compose()
{
    window = create_window({ .title = "mAyAlipi", .width = WW, .height = HH });
    window->show();

    initsh();
    initlog();

    // typewriter sensors
    // NOTE here follows some dumb code
    on_key_pressed(window, IO::Keys::A, []() { f.cA(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::B, []() { f.cB(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::C, []() { f.cC(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::D, []() { f.cD(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::E, []() { f.cE(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::F, []() { f.cF(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::G, []() { f.cG(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::H, []() { f.cH(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::I, []() { f.cI(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::J, []() { f.cJ(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::K, []() { f.cK(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::L, []() { f.cL(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::M, []() { f.cM(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N, []() { f.cN(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::O, []() { f.cO(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::P, []() { f.cP(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Q, []() { f.cQ(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::R, []() { f.cR(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::S, []() { f.cS(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::T, []() { f.cT(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::U, []() { f.cU(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::V, []() { f.cV(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::W, []() { f.cW(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::X, []() { f.cX(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Y, []() { f.cY(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Z, []() { f.cZ(); f.mvhd(); });

    on_key_pressed(window, IO::Keys::N0, []() { f.c0(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N1, []() { f.c1(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N2, []() { f.c2(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N3, []() { f.c3(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N4, []() { f.c4(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N5, []() { f.c5(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N6, []() { f.c6(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N7, []() { f.c7(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N8, []() { f.c8(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::N9, []() { f.c9(); f.mvhd(); });

    on_key_pressed(window, IO::Keys::Slash,     []() { f.cSlash(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Semicolon, []() { f.cSemicolon(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Period,    []() { f.cPeriod(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Comma,     []() { f.cComma(); f.mvhd(); });
    on_key_pressed(window, IO::Keys::Space,     []() { f.cSP(); });

    on_key_pressed(window, IO::Keys::Enter, []() {
        std::string cmd=f.enter();
        std::cout<<cmd<<"\n";
        if(cmd=="CLR")
        {
            brushState=0;
            std::cout<<"erasing...\n";

            rmpath();
            rmskel();
        }
    });

    // some helpful info
    tlog("LCLK TO ADD POINT, RCLK TO END STROKE");

    // L-clk
    on_mouse_pressed(window, IO::MouseButtons::Left, [](double xx, double yy) {
        if(brushState==0)
        {
            brushState=1; // brush is now stroking
            addpath();
        }

        tlog(std::format("[{}] {}, {}", brushState, r3(mouseX), r3(mouseY)));
        addskel(mouseX,mouseY);
        glm::vec3 pn(mouseX,mouseY,0.0);
        nds[nds.size()-1]->add_control_point({ pn, c, thk });
    });

    // R-clk
    on_mouse_pressed(window, IO::MouseButtons::Right, [](double xx, double yy) {
        glm::vec3 pn(mouseX,mouseY,0.0);
        nds[nds.size()-1]->add_control_point({ pn, c, thk });

        brushState=0; // reset brush state
        tlog(std::format("STROKE END {}, {}", r3(mouseX), r3(mouseY)));
        rmskel();
    });

    on_mouse_move(window, [](double xx, double yy) {
        // convert from raw co-ordinates to NDC
        // and make mouse globally available
        mouseX=(xx / WW) * 2 - 1;
        mouseY=-((yy / HH) * 2 - 1);
    });

    // ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() { MayaFlux::Unblock(); });
}
