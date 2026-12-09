#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"
#include "plsys.hpp"

void settings() {}

// ============================================================
//  globals + interpreter
// ============================================================
vyAkaraNa v; // the L-system grammar
std::shared_ptr<LineSegmentsNode> lines; // the foundation
std::shared_ptr<T2> k; // turtle pointer
std::deque<std::shared_ptr<T2>> Q; // turtle stack
//
long unsigned int cur = 0; // tape cursor
int ctr = 0;
const int lim = 360;

// tape iterator
void curnxt()
{
    ++cur;
    if(cur>=v._P.length())
    {
        cur=0;
        k->reset();
        Q.clear();
    }
}

// cmd is the expression command
float read_param(std::string cmd)
{
    size_t j = cmd.find(')', cur);
    if (j == std::string::npos) throw std::runtime_error("incomplete param");

    float val = std::stof(cmd.substr(cur, j - cur));
    cur = (int)j;

    return val;
}

// the "program" followed by the turtle
// sn is just a sine wave node for now
void cara(auto sn)
{
    if (v._P.empty()) return;
    std::string& cmd = v._P;

    char c = cmd[cur];
    if (c == '[')
    {
        auto _t=std::make_shared<T2>(k);
        Q.push_back(_t);
        curnxt();
        return;
    }
    if (c == ']')
    {
        if (!Q.empty())
        {
            k = Q.back();
            Q.pop_back();
        }
        curnxt();
        return;
    }
    if (c == '^') { k->pu(); curnxt(); return; }
    if (c == '!') { k->pd(); curnxt(); return; }

    // look for command name + (
    size_t i = cmd.find('(', cur);
    if (i == std::string::npos) { curnxt(); return; }

    std::string tcmd = cmd.substr(cur, i - cur);
    cur = (int)i + 1;

    if(tcmd == "f")
    {
        k->fd(read_param(cmd));
        sn->set_amplitude(std::abs(0.3 * k->x / WW));
    }
    else if (tcmd == "b") k->bk(read_param(cmd));
    else if (tcmd == "l")
    {
        k->lt(read_param(cmd));
        sn->set_frequency(160.f + k->a*3.f);
    }
    else if (tcmd == "r")
    {
        k->rt(read_param(cmd));
        sn->set_frequency(160.f + k->a*3.f);
    }
    else if (tcmd == "R") k->setr(read_param(cmd));
    else if (tcmd == "G") k->setg(read_param(cmd));
    else if (tcmd == "B") k->setb(read_param(cmd));
    else
    {
        // skip unknown command
        size_t j = cmd.find(')', cur);
        if (j != std::string::npos) cur = (int)j;
    }
    curnxt();
}

auto txtmagic(auto window)
{
    Portal::Text::set_default_font("Courier", "Regular", 20);
    const uint32_t rw = 400, rh = 60;
    const uint32_t px = 20, py = 20;  // top-left in window pixels

    auto tl = normalize_coords(px, py, window);
    auto br = normalize_coords(px + rw, py + rh, window);
    auto text_buf = Portal::Text::press(
        "L-system rules!",
        {
            .color = { 1.f, 1.f, 1.f, 1.f },
            .render_bounds = { rw, rh },   // pixel size of the raster buffer
        }
    ) | Graphics;

    text_buf->setup_rendering({ .target_window = window });
    text_buf->set_scale(0.5*(br.x - tl.x), 0.5*(tl.y - br.y));  // NDC extent
    text_buf->set_position(-0.78f, -0.986f);           // NDC centre

    return text_buf;
}

void initlines(auto window)
{
    lines=vega.LineSegmentsNode(4096) | Graphics;
    std::shared_ptr<GeometryBuffer> buffer= vega.GeometryBuffer(lines) | Graphics;
    buffer->setup_rendering({ .target_window = window, .topology = Portal::Graphics::PrimitiveTopology::LINE_LIST });
}

// entry pointo
void compose()
{
    auto window = MayaFlux::create_window({ "parametric L-systems", WW, HH });
    window->show();
    initlines(window); // mayaflux line setup magic

    k = std::make_shared<T2>(); // turtle
    k->init(lines); // make lines node available to turtle

    // the L-grammar!
    // expression n 0.5 * means n * 0.5
    // it is in reverse polish notation
    // below grammar produces a distorted H-tree kind of pattern
    v.addrule("A(n,c)", "R(c)G(255 c -)B(255 c -)f(n)[l(90)A(n 0.56 *,c 0.6 *)][r(96)A(n 0.48 *,c 0.8 *)]");
    v.addrule("P()", "^b(600)!A(800,254)");

    // initial rules evaluation
    for(int i=0;i<9;i++) v.evalrules();

    std::cout<<"_P len = "<<v._P.length()<<std::endl; // watch this if blows up

    // sine wave init with volume zero
    auto sn=vega.Sine(512.0f, 0.0f) | Audio[{0,1}];

    // text buffer magic
    auto text_buf=txtmagic(window);

    // refresh. basically the draw loop
    schedule_metro(1.0/60.0, [text_buf,sn]() {
        Portal::Text::repress(text_buf, std::format("ctr={}",ctr), { 0.f, 1.f, 1.f, 1.f });
        cara(sn);
        ctr++;
    });

    // ESC to quit
    on_key_pressed(window, IO::Keys::Escape, [text_buf]() { MayaFlux::Unblock(); });
    // space to retrigger
    on_key_pressed(window, IO::Keys::Space, [text_buf]() {
        Portal::Text::repress(text_buf, std::format("<space>"), { 1.f, 1.f, 0.f, 1.f });
    });
}
