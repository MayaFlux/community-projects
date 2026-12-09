#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"
#include "fontext.hpp"

void settings()
{}

// globals
T2 z; // text display turtle
T2 o; // drawing turtle
FT f; // the turtletype "font"
//
double step=100.0; // /150 followed by <enter> will set step to 150
double turn=45.0; // ;90 followed by <enter> will set turn to 90
int clk=0;
int tgap=60; // default time gap
//
std::string ttape("FULLFDFFR"); // turtle instruction tape

void compose()
{
    auto w=create_window({"turtle control", WW, HH});
    w->show();

    o.init(w); // drawing turtle
    z.init(w); // typewriter turtle
    z.pu(); // move turtle to bottom left
        z.lt(90); z.fd(1360); z.lt(90); z.fd(750); z.rt(180);
    z.pd();
    f.init(&z,64.0); // turtle font init

    // typewriter sensors
    on_key_pressed(w, IO::Keys::A, []() { f.cA(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::B, []() { f.cB(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::C, []() { f.cC(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::D, []() { f.cD(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::E, []() { f.cE(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::F, []() { f.cF(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::G, []() { f.cG(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::H, []() { f.cH(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::I, []() { f.cI(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::J, []() { f.cJ(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::K, []() { f.cK(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::L, []() { f.cL(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::M, []() { f.cM(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N, []() { f.cN(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::O, []() { f.cO(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::P, []() { f.cP(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Q, []() { f.cQ(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::R, []() { f.cR(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::S, []() { f.cS(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::T, []() { f.cT(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::U, []() { f.cU(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::V, []() { f.cV(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::W, []() { f.cW(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::X, []() { f.cX(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Y, []() { f.cY(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Z, []() { f.cZ(); f.mvhd(); });

    on_key_pressed(w, IO::Keys::N0, []() { f.c0(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N1, []() { f.c1(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N2, []() { f.c2(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N3, []() { f.c3(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N4, []() { f.c4(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N5, []() { f.c5(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N6, []() { f.c6(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N7, []() { f.c7(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N8, []() { f.c8(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::N9, []() { f.c9(); f.mvhd(); });

    on_key_pressed(w, IO::Keys::Slash, []() { f.cSlash(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Semicolon, []() { f.cSemicolon(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Period, []() { f.cPeriod(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Space, []() { f.cSP(); });
    on_key_pressed(w, IO::Keys::Enter, []() {
        o.reset();
        std::string cmd=f.enter();

        // / -> step
        // ; -> turn
        // U -> turtle clock frequency
        if(cmd[0]=='/') step=std::stod(cmd.substr(1));
        else if(cmd[0]==';') turn=std::stod(cmd.substr(1));
        else if(cmd[0]=='T') tgap=std::stoi(cmd.substr(1));
        else if(cmd[0]=='R') o.color.r=std::stod(cmd.substr(1));
        else if(cmd[0]=='G') o.color.g=std::stod(cmd.substr(1));
        else if(cmd[0]=='B') o.color.b=std::stod(cmd.substr(1));
        else ttape=cmd;

        std::cout<<"/ "<<step<<" ; "<<turn<<"\n";
        std::cout<<"T: "<<ttape<<"\n";
    });

    // turtle clock
    schedule_metro(1.0/60.0, []() {
        if(clk%tgap==0)
        {
            for(int i=0;i<ttape.length();i++)
            {
                switch(ttape[i])
                {
                    case 'F': o.fd(step); break;
                    case 'L': o.lt(turn); break;
                    case 'R': o.rt(turn); break;
                    case 'D': o.pd(); break;
                    case 'U': o.pu(); break;
                }
            }
        }
        clk++;
    });

    // press ESC to quit
    on_key_pressed(w, IO::Keys::Escape, []() {
        MayaFlux::Unblock();
    });
}
