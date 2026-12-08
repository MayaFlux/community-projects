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
