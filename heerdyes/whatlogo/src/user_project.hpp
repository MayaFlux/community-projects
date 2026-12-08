#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"
#include "fontext.hpp"

void settings()
{}

T2 z;
FT f;

void compose()
{
    auto w=create_window({"", WW, HH});
    w->show();

    z.init(w);
    z.pu(); // move turtle to bottom left
        z.lt(90); z.fd(1360); z.lt(90); z.fd(750); z.rt(180);
    z.pd();
    f.init(&z,64.0); // turtle font init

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
    on_key_pressed(w, IO::Keys::P, []() { f.cP(); f.mvhd(); });
    on_key_pressed(w, IO::Keys::Space, []() { f.cSP(); });
    on_key_pressed(w, IO::Keys::Enter, []() {
        std::string cs=f.enter();
        std::cout<<cs<<"\n";
    });

    // press ESC to quit
    on_key_pressed(w, IO::Keys::Escape, []() {
        MayaFlux::Unblock();
    });
}
