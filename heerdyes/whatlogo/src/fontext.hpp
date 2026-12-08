class FT
{
public:
    T2 *z;
    double sz;
    std::string ln;
    glm::vec3 orig;

    void pr()
    {
        z->push();
        z->pu(); z->fd(sz*0.25); z->rt(30); z->pd();

        // triangle prompt
        for(int i=0;i<3;i++)
        {
            z->fd(sz*0.5);
            z->lt(120);
        }

        z->pop();
    }

    void init(T2 *_z, double scale)
    {
        z=_z;
        orig=z->getxya();
        sz=scale;

        pr();
        mvhd();
    }

    std::string enter()
    {
        std::string cmd=ln;
        ln.clear();
        z->reset();
        z->setxya(orig);
        pr(); mvhd();
        return cmd;
    }

    void cA()
    {
        ln.push_back('A');
        z->push();
        z->fd(sz);
        z->rt(90);
        z->fd(sz/2.0);
        z->rt(90);
        z->fd(sz);
        z->bk(sz/2.0);
        z->rt(90);
        z->fd(sz/2.0);
        z->pop();
    }

    void rc()
    {
        z->fd(sz*0.45);
        z->rt(45);
        z->fd(sz*0.05);
        z->rt(45);
        z->fd(sz*0.42);
        z->rt(45);
        z->fd(sz*0.05);
        z->rt(45);
        z->fd(sz*0.45);
    }

    void cB()
    {
        ln.push_back('B');
        z->push();
        z->fd(sz);
        z->rt(90);
        rc();
        z->rt(180);
        rc();
        z->pop();
    }

    void lC()
    {
        z->fd(sz);
        z->rt(90);
        z->fd(sz*0.5);
        z->rt(90);
        z->fd(sz*0.05);
        z->pu(); z->bk(sz*0.05); z->lt(90); z->bk(sz*0.5); z->lt(90); z->bk(sz); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->lt(90);
        z->fd(sz*0.05);
    }

    void cC()
    {
        ln.push_back('C');
        z->push();
        z->fd(sz);
        z->rt(90);
        z->fd(sz*0.5);
        z->rt(90);
        z->fd(sz*0.05);
        z->pu(); z->bk(sz*0.05); z->lt(90); z->bk(sz*0.5); z->lt(90); z->bk(sz); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->lt(90);
        z->fd(sz*0.05);
        z->pop();
    }

    void cD()
    {
        ln.push_back('D');
        z->push();
        z->fd(sz);
        z->rt(90);
        z->fd(sz*0.45);
        z->rt(45);
        z->fd(sz*0.05);
        z->rt(45);
        z->fd(sz*0.92);
        z->rt(45);
        z->fd(sz*0.05);
        z->rt(45);
        z->fd(sz*0.45);
        z->pop();
    }

    void cE()
    {
        ln.push_back('E');
        z->push();
        z->fd(sz);
        z->rt(90);
        z->fd(sz*0.5);
        z->pu(); z->bk(sz*0.5); z->lt(90); z->bk(sz*0.5); z->rt(90); z->pd();
        z->fd(sz*0.4);
        z->pu(); z->bk(sz*0.4); z->lt(90); z->bk(sz*0.5); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->pop();
    }

    void cF()
    {
        ln.push_back('F');
        z->push();
        z->fd(sz);
        z->rt(90);
        z->fd(sz*0.5);
        z->pu(); z->bk(sz*0.5); z->lt(90); z->bk(sz*0.5); z->rt(90); z->pd();
        z->fd(sz*0.4);
        z->pop();
    }

    void cG()
    {
        ln.push_back('G');
        z->push();
        lC();
        z->fd(sz*0.45);
        z->lt(90);
        z->fd(sz*0.25);
        z->pop();
    }

    void cH()
    {
        ln.push_back('H');
        z->push();
        z->fd(sz);
        z->pu(); z->bk(sz*0.5); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->pu(); z->lt(90); z->fd(sz*0.5); z->pd();
        z->bk(sz);
        z->pop();
    }

    void cI()
    {
        ln.push_back('I');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->pd();
        z->fd(sz);
        z->pu(); z->lt(90); z->fd(sz*0.05); z->pd();
        z->bk(sz*0.1);
        z->pu(); z->fd(sz*0.05); z->lt(90); z->fd(sz); z->rt(90); z->fd(sz*0.05); z->pd();
        z->bk(sz*0.1);
        z->pop();
    }

    void cJ()
    {
        ln.push_back('J');
        z->push();
        z->pu(); z->fd(sz*0.2); z->pd();
        z->bk(sz*0.2);
        z->rt(90);
        z->fd(sz*0.5);
        z->lt(90);
        z->fd(sz);
        z->lt(90);
        z->fd(sz*0.1);
        z->pop();
    }

    void cP()
    {
        ln.push_back('P');
        z->push();
        z->fd(sz);
        z->rt(90);
        rc();
        z->pop();
    }

    void mvhd()
    {
        z->pu();
        z->rt(90);
        z->fd(sz);
        z->lt(90);
        z->pd();
    }

    void cSP()
    {
        ln.push_back(' ');
        mvhd();
    }
};
