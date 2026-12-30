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

    void thicken(double th) { z->thickness(th); }

    void init(T2 *_z, double scale)
    {
        z=_z;
        orig=z->getxya();
        sz=scale;

        pr();
        mvhd();
    }

    void feedc(char c)
    {
        switch(c)
        {
            case 'A': cA(); mvhd(); break;
            case 'B': cB(); mvhd(); break;
            case 'C': cC(); mvhd(); break;
            case 'D': cD(); mvhd(); break;
            case 'E': cE(); mvhd(); break;
            case 'F': cF(); mvhd(); break;
            case 'G': cG(); mvhd(); break;
            case 'H': cH(); mvhd(); break;
            case 'I': cI(); mvhd(); break;
            case 'J': cJ(); mvhd(); break;
            case 'K': cK(); mvhd(); break;
            case 'L': cL(); mvhd(); break;
            case 'M': cM(); mvhd(); break;
            case 'N': cN(); mvhd(); break;
            case 'O': cO(); mvhd(); break;
            case 'P': cP(); mvhd(); break;
            case 'Q': cQ(); mvhd(); break;
            case 'R': cR(); mvhd(); break;
            case 'S': cS(); mvhd(); break;
            case 'T': cT(); mvhd(); break;
            case 'U': cU(); mvhd(); break;
            case 'V': cV(); mvhd(); break;
            case 'W': cW(); mvhd(); break;
            case 'X': cX(); mvhd(); break;
            case 'Y': cY(); mvhd(); break;
            case 'Z': cZ(); mvhd(); break;
            case '0': c0(); mvhd(); break;
            case '1': c1(); mvhd(); break;
            case '2': c2(); mvhd(); break;
            case '3': c3(); mvhd(); break;
            case '4': c4(); mvhd(); break;
            case '5': c5(); mvhd(); break;
            case '6': c6(); mvhd(); break;
            case '7': c7(); mvhd(); break;
            case '8': c8(); mvhd(); break;
            case '9': c9(); mvhd(); break;
            case ',': cComma(); mvhd(); break;
            case ' ': cSP(); break;
            case ';': cSemicolon(); mvhd(); break;
            case '.': cPeriod(); mvhd(); break;
            case '/': cSlash(); mvhd(); break;
        }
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

    void lc()
    {
        z->fd(sz*0.45);
        z->lt(45);
        z->fd(sz*0.05);
        z->lt(45);
        z->fd(sz*0.42);
        z->lt(45);
        z->fd(sz*0.05);
        z->lt(45);
        z->fd(sz*0.45);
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
        z->fd(sz*0.25);
        z->rt(45);
        z->fd(sz*0.25);
        z->rt(45);
        z->fd(sz*0.648);
        z->rt(45);
        z->fd(sz*0.25);
        z->rt(45);
        z->fd(sz*0.25);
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

    void cK()
    {
        ln.push_back('K');
        z->push();
        z->fd(sz);
        z->pu(); z->bk(sz*0.5); z->pd();
        z->rt(40);
        z->fd(sz*0.65);
        z->pu(); z->bk(sz*0.65); z->rt(100); z->pd();
        z->fd(sz*0.65);
        z->pop();
    }

    void cL()
    {
        ln.push_back('L');
        z->push();
        z->fd(sz);
        z->pu(); z->bk(sz); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->pop();
    }

    void cM()
    {
        ln.push_back('M');
        z->push();
        z->fd(sz);
        z->rt(160);
        z->fd(sz);
        z->lt(140);
        z->fd(sz);
        z->rt(160);
        z->fd(sz);
        z->pop();
    }

    void cN()
    {
        ln.push_back('N');
        z->push();
        z->pu(); z->bk(sz*0.051); z->pd();
        z->fd(sz);
        z->rt(150);
        z->fd(sz);
        z->lt(150);
        z->fd(sz);
        z->pop();
    }

    void rrect()
    {
        z->pu(); z->fd(sz*0.05); z->pd();

        for(int i=0;i<2;i++)
        {
            z->fd(sz*0.9);
            z->rt(45);
            z->fd(sz*0.05);
            z->rt(45);

            z->fd(sz*0.4);
            z->rt(45);
            z->fd(sz*0.05);
            z->rt(45);
        }
    }

    void cO()
    {
        ln.push_back('O');
        z->push();
        rrect();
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

    void cQ()
    {
        ln.push_back('Q');
        z->push();
        rrect();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.1); z->pd();
        z->rt(135);
        z->fd(sz*0.38);
        z->pop();
    }

    void cR()
    {
        ln.push_back('R');
        z->push();
        z->fd(sz);
        z->rt(90);
        rc();
        z->pu(); z->bk(sz*0.22); z->pd();
        z->lt(120);
        z->fd(sz*0.56);
        z->pop();
    }

    void cS()
    {
        ln.push_back('S');
        z->push();
        z->pu(); z->fd(sz); z->rt(90); z->fd(sz*0.5); z->rt(90); z->fd(sz*0.2); z->rt(135); z->pd();

        for(int i=0;i<2;i++)
        {
            z->fd(sz*0.4);
            z->lt(90);
        }

        z->fd(sz*0.8);
        for(int i=0;i<2;i++)
        {
            z->rt(90);
            z->fd(sz*0.4);
        }

        z->pop();
    }

    void cT()
    {
        ln.push_back('T');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->pd();
        z->fd(sz);
        z->pu(); z->lt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.05); z->rt(180); z->pd();
        z->fd(sz*0.05);
        z->rt(90);
        z->fd(sz*0.5);
        z->rt(90);
        z->fd(sz*0.05);
        z->pop();
    }

    void cU()
    {
        ln.push_back('U');
        z->push();
        z->pu(); z->fd(sz); z->pd();
        z->bk(sz);
        z->rt(90);
        z->fd(sz*0.5);
        z->lt(90);
        z->fd(sz);
        z->pop();
    }

    void cV()
    {
        ln.push_back('V');
        z->push();
        z->pu(); z->fd(sz*0.96); z->rt(160); z->pd();
        z->fd(sz);
        z->lt(140);
        z->fd(sz);
        z->pop();
    }

    void cW()
    {
        ln.push_back('W');
        z->push();
        z->pu(); z->fd(sz); z->pd();
        z->bk(sz);
        z->rt(20);
        z->fd(sz*0.64);
        z->lt(40);
        z->bk(sz*0.64);
        z->rt(20);
        z->fd(sz);
        z->pop();
    }

    void cX()
    {
        ln.push_back('X');
        z->push();
        z->pu(); z->fd(sz*0.96); z->lt(30); z->pd();
        z->bk(sz*1.1);
        z->rt(30);
        z->pu(); z->fd(sz*0.96); z->rt(30); z->pd();
        z->bk(sz*1.1);
        z->pop();
    }

    void cY()
    {
        ln.push_back('Y');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->pd();
        z->fd(sz*0.5);
        z->lt(26.5);
        z->fd(sz*0.56);
        z->pu(); z->bk(sz*0.56); z->rt(53); z->pd();
        z->fd(sz*0.56);
        z->pop();
    }

    void cZ()
    {
        ln.push_back('Z');
        z->push();
        z->pu(); z->fd(sz); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->lt(63.5);
        z->bk(sz*1.11);
        z->rt(63.5);
        z->fd(sz*0.5);
        z->pop();
    }

    void c0()
    {
        ln.push_back('0');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.1); z->rt(90); z->pd();
        for(int i=0;i<16;i++)
        {
            z->fd(sz*0.15);
            z->lt(22.5);
        }
        z->pop();
    }

    void c1()
    {
        ln.push_back('1');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->pd();
        z->fd(sz);
        z->rt(30);
        z->bk(sz*0.1);
        z->pop();
    }

    void c2()
    {
        ln.push_back('2');
        z->push();
        z->rt(90);
        z->fd(sz*0.5);
        z->pu(); z->bk(sz*0.5); z->lt(90); z->pd();
        z->fd(sz*0.25);
        z->rt(45);
        z->fd(sz*0.7);
        z->lt(45);
        z->fd(sz*0.25);
        z->lt(90);
        z->fd(sz*0.4);
        z->lt(54);
        z->fd(sz*0.1);
        z->lt(18);
        z->fd(sz*0.1);
        z->pop();
    }

    void c3()
    {
        ln.push_back('3');
        z->push();
        z->pu(); z->fd(sz); z->rt(90); z->pd();
        rc();
        z->rt(180);
        rc();
        z->pop();
    }

    void c4()
    {
        ln.push_back('4');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.45); z->lt(90); z->pd();
        z->fd(sz);
        z->rt(45);
        z->bk(sz*0.7);
        z->rt(45);
        z->fd(sz*0.51);
        z->pop();
    }

    void c5()
    {
        ln.push_back('5');
        z->push();
        z->pu(); z->fd(sz*0.95); z->rt(90); z->fd(sz*0.45); z->lt(180); z->pd();
        z->fd(sz*0.45);
        z->lt(90);
        z->fd(sz*0.4);
        z->lt(90);
        rc();
        z->pop();
    }

    void c6()
    {
        ln.push_back('6');
        z->push();
        lC();
        z->fd(sz*0.45);
        z->lt(90);
        z->fd(sz*0.5);
        z->pop();
    }

    void c7()
    {
        ln.push_back('7');
        z->push();
        z->pu(); z->fd(sz); z->rt(90); z->pd();
        z->fd(sz*0.5);
        z->lt(63.5);
        z->bk(sz*1.11);
        z->pop();
    }

    void sqr(double g)
    {
        for(int i=0;i<4;i++)
        {
            z->fd(g);
            z->lt(90);
        }
    }

    void c8()
    {
        ln.push_back('8');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.5); z->rt(45); z->pd();
        sqr(sz*0.36);
        z->lt(180);
        sqr(sz*0.36);
        z->pop();
    }

    void c9()
    {
        ln.push_back('9');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.5); z->lt(90); z->pd();
        z->fd(sz);
        z->lt(90);
        lc();
        z->pop();
    }

    void cSlash()
    {
        ln.push_back('/');
        z->push();
        z->rt(26.5);
        z->fd(sz*1.11);
        z->pop();
    }

    void cSemicolon()
    {
        ln.push_back(';');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.45); z->rt(90); z->pd();
        sqr(sz*0.1);
        z->lt(90);
        z->pu(); z->bk(sz*0.4); z->rt(90); z->pd();
        sqr(sz*0.1);
        z->pu(); z->fd(sz*0.1); z->lt(30); z->pd();
        z->bk(sz*0.27);
        z->pop();
    }

    void cComma()
    {
        ln.push_back(',');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->lt(90); z->fd(sz*0.05); z->rt(90); z->pd();
        sqr(sz*0.1);
        z->pu(); z->fd(sz*0.1); z->lt(30); z->pd();
        z->bk(sz*0.27);
        z->pop();
    }

    void cPeriod()
    {
        ln.push_back('.');
        z->push();
        z->pu(); z->rt(90); z->fd(sz*0.25); z->pd();
        sqr(sz*0.1);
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
