#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"

void settings() {}

std::vector<T2> swarm;
double t=0.0;

void turtleflow()
{
    for(int i=0;i<swarm.size();i++)
    {
        T2 &ti=swarm[i]; // i, turtle

        // i must be sensitive to others in the flock
        double ngac=0.0;
        for(int j=0;j<swarm.size();j++)
        {
            if(i==j) continue; // ignore self

            T2 &tj=swarm[j]; // my neighbor
            double xd=ti.x-tj.x;
            double yd=ti.y-tj.y;
            double d2=xd*xd + yd*yd; // distance (squared) to neighbor

            // i see my neighbor and find the angle of my head
            double ng=glm::degrees(glm::atan(yd/xd));

            if(d2<32000) // neighbor is too close
            {
                double cng=ng+180.0; // must try to face opposite direction
                cng=cng>360.0?cng-360.0:cng;
                ngac+=cng;
            }
            else ngac+=ng; // hmm.. neighbor far away... must seek them
        }

        // control the "swarmy"ness
        ti.a=(ti.a+ngac) / swarm.size();

        // must be a chameleon and change colors
        ti.color.r=0.5 + 0.5 * std::sin(t*ti.a);
        ti.color.g=0.5 + 0.5 * std::sin(glm::radians(ti.x));
        ti.color.b=0.5 + 0.5 * std::sin(glm::radians(ti.y));

        // for now i cruise at fixed speed
        ti.fd(8);
    }
}

void compose()
{
    auto window = create_window({ "t-swarm", WW, HH });
    window->show();

    // initialize turtle swarm
    for(int i=-6;i<6;i++)
    {
        T2 t2;
        t2.init(window);
        t2.x=i*90.0;
        swarm.push_back(t2);
    }

    // let swarm follow itself
    MayaFlux::schedule_metro(1.0/30.0, []() {
        turtleflow();
        t+=0.0051;
    });

    // press ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() {
        MayaFlux::Unblock();
    });
}
