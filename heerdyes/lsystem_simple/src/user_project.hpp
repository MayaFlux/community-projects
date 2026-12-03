#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "MayaFlux/Kinesis/Geometry2D.hpp"
#include "turtle.hpp"

void settings() {}

// globals are obviously needed :-D
T2 z;
double step=11.0;
double turn=45.0;

// grammar
std::string L("F");
std::string F("F^F!--F+++");

// turtle follows the "program" that the grammar generates
void tvmproc()
{
    for(int i=0;i<L.length();i++)
    {
        switch(L[i])
        {
            case 'F':
                z.fd(step);
                break;
            case '+':
                z.lt(turn);
                break;
            case '-':
                z.rt(turn);
                break;
            case '^':
                z.pu();
                break;
            case '!':
                z.pd();
                break;
        }
    }
}

// the string rewriting process
// oversimplified to only replace 'F'
void rewr8()
{
    std::string tmp;
    for(int i=0;i<L.length();i++)
    {
        if(L[i]=='F')
            tmp.append(F);
        else
            tmp.push_back(L[i]);
    }
    std::cout<<tmp.length()<<"\n";
    L=tmp;
}

void compose()
{
    auto window = create_window({ "L-systems", WW, HH });
    window->show();

    // initialize turtle
    z.init(window);

    // L-system expansion
    tvmproc();

    // press ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() {
        z.reset();
        MayaFlux::Unblock();
    });

    // press SPACE to grow the L-system
    on_key_pressed(window, IO::Keys::Space, []() {
        rewr8();
        z.reset(); // reset turtle to prevent accumulation
        tvmproc();
    });
}
