#pragma once

#include "MayaFlux/MayaFlux.hpp"
#include "turtle.hpp"

void settings()
{}

std::vector<T2> swarm;

void turtleflow()
{
    for(int i=0;i<swarm.size();i++)
    {
        T2 &ti=swarm[i];

        double ngac=0.0;
        for(int j=0;j<swarm.size();j++)
        {
            if(i==j) continue;

            T2 &tj=swarm[j];
            double xd=ti.x-tj.x;
            double yd=ti.y-tj.y;
            double d2=xd*xd + yd*yd;
            double ng=glm::degrees(glm::atan(yd/xd));

            if(d2<32000)
            {
                double cng=ng+180.0;
                cng=cng>360.0?cng-360.0:cng;
                ngac+=cng;
            }
            else ngac+=ng;
        }

        ti.a=(ti.a+ngac) / swarm.size();
        ti.fd(15);
    }
}

void compose()
{
    auto window = create_window({ "t-swarm", WW, HH });
    window->show();

    // initialize turtle swarm
    for(int i=-4;i<4;i++)
    {
        T2 t;
        t.init(window);
        t.x=i*127.0;
        t.a=90.0+3.0*i;
        swarm.push_back(t);
    }

    // navigate swarm
    MayaFlux::schedule_metro(1.0/30.0, []() {
        turtleflow();
    });

    // press ESC to quit
    on_key_pressed(window, IO::Keys::Escape, []() {
        MayaFlux::Unblock();
    });
}
