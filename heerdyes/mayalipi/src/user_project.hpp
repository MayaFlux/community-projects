#pragma once

#include "MayaFlux/MayaFlux.hpp"
#define WW 1600
#define HH 900
#define AR ((float)WW / (float)HH)

void settings() {}

class sy
{
public:
    std::vector<std::shared_ptr<PathGeneratorNode>> paths;
    glm::vec3 p;
    glm::vec4 c;
    std::string cmap;
    bool pd;
    float thk;
    std::shared_ptr<Core::Window> window;
    float jmp;

    sy(auto w, std::string _cm)
    {
        window=w;
        cmap=_cm;
        c=glm::vec4(0.4,1.0,1.0,1.0);
        pd=true;
        thk=0.4f;
        jmp=0.05;
    }

    void Arambha()
    {
        auto path = vega.PathGeneratorNode(Kinesis::InterpolationMode::BSPLINE, 32, 64) | Graphics;
        path->add_control_point({ p, c, thk });

        auto geom = vega.GeometryBuffer(path) | Graphics;
        geom->setup_rendering({
            .target_window = window,
            .topology = Portal::Graphics::PrimitiveTopology::LINE_STRIP
        });

        paths.push_back(path);
    }

    void n(float r)
    {
        p = p + glm::vec3(0.0f, r, 0.0f);
        if(pd) paths[paths.size()-1]->add_control_point({ p, c, thk });
    }

    void e(float r)
    {
        p = p + glm::vec3(r/AR, 0.0f, 0.0f);
        if(pd) paths[paths.size()-1]->add_control_point({ p, c, thk });
    }

    void w(float r)
    {
        p = p + glm::vec3(-r/AR, 0.0f, 0.0f);
        if(pd) paths[paths.size()-1]->add_control_point({ p, c, thk });
    }

    void s(float r)
    {
        p = p + glm::vec3(0.0f, -r, 0.0f);
        if(pd) paths[paths.size()-1]->add_control_point({ p, c, thk });
    }

    void flo()
    {
        for(auto &c : cmap)
        {
            switch(c)
            {
                case 'n': n(jmp); break;
                case 'e': e(jmp); break;
                case 'w': w(jmp); break;
                case 's': s(jmp); break;
                case 'u': pd=false; break;
                case 'd': pd=true; Arambha(); break;
            }
        }
    }

    void drawat(glm::vec3 loc)
    {
        pd=true;
        p=loc;
        Arambha();
        flo();
    }
};

// globals
std::shared_ptr<Core::Window> window;
std::vector<sy> syms;

glm::vec3 p;
glm::vec3 cpos(-0.9f,0.84f,0.f);
glm::vec3 rpos(-0.9f,0.84f,0.f);

float thk=0.4f;
float ar=(float)WW / (float)HH;
float icd=0.10;
float ird=-0.18;

// a nonsense script for a nonsensical language
void initsyms()
{
    // n,s,e,w are north, south, east and west respectively
    syms.push_back(sy(window, "eesweswwunedeeundss")); // A
    syms.push_back(sy(window, "eswnnn"));
    syms.push_back(sy(window, "eeswwss"));
    syms.push_back(sy(window, "nennssw"));
    syms.push_back(sy(window, "enwssee")); // E
    syms.push_back(sy(window, "wenween"));
    syms.push_back(sy(window, "eeswesww"));
    syms.push_back(sy(window, "sweenes"));
    syms.push_back(sy(window, "newse"));   // I
    syms.push_back(sy(window, "nennssw"));
    syms.push_back(sy(window, "enwssee"));
    syms.push_back(sy(window, "sennnes"));
    syms.push_back(sy(window, "newse"));   // M
    syms.push_back(sy(window, "nennssw"));
    syms.push_back(sy(window, "enwssee"));
    syms.push_back(sy(window, "sennnes"));
    syms.push_back(sy(window, "newse"));   // Q
    syms.push_back(sy(window, "nennssw"));
    syms.push_back(sy(window, "enwssee"));
    syms.push_back(sy(window, "sennnes"));
    syms.push_back(sy(window, "newse"));   // U
    syms.push_back(sy(window, "nennssw"));
    syms.push_back(sy(window, "enwssee"));
    syms.push_back(sy(window, "sennnes"));
    syms.push_back(sy(window, "newse"));   // Y
    syms.push_back(sy(window, "nennssw"));
}

void mvhd()
{
    cpos = cpos + glm::vec3(icd,0.0f,0.0f);
}

void crlf()
{
    rpos = rpos + glm::vec3(0.0f,ird,0.0f);
    cpos = rpos;
}

void compose()
{
    window = create_window({ .title = "mAyAlipi", .width = WW, .height = HH });
    initsyms();
    window->show();

    // draw your own symbol
    // on_key_pressed(window, IO::Keys::Right, []() { e(jmp); });
    // on_key_pressed(window, IO::Keys::Left,  []() { w(jmp); });
    // on_key_pressed(window, IO::Keys::Down,  []() { s(jmp); });
    // on_key_pressed(window, IO::Keys::Up,    []() { n(jmp); });

    // lipi
    on_key_pressed(window, IO::Keys::A,     []() { syms[0].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::B,     []() { syms[1].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::C,     []() { syms[2].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::D,     []() { syms[3].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::E,     []() { syms[4].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::F,     []() { syms[5].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::G,     []() { syms[6].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::H,     []() { syms[7].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::I,     []() { syms[8].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::J,     []() { syms[9].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::K,     []() { syms[10].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::L,     []() { syms[11].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::M,     []() { syms[12].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::N,     []() { syms[13].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::O,     []() { syms[14].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::P,     []() { syms[15].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::Q,     []() { syms[16].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::R,     []() { syms[17].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::S,     []() { syms[18].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::T,     []() { syms[19].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::U,     []() { syms[20].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::V,     []() { syms[21].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::W,     []() { syms[22].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::X,     []() { syms[23].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::Y,     []() { syms[24].drawat(cpos); mvhd(); });
    on_key_pressed(window, IO::Keys::Z,     []() { syms[25].drawat(cpos); mvhd(); });

    //
    on_key_pressed(window, IO::Keys::Enter, []() { crlf(); });
    on_key_pressed(window, IO::Keys::Space, []() { mvhd(); });

    // ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() { MayaFlux::Unblock(); });
}
