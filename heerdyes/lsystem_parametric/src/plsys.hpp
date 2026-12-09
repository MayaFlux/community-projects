#pragma once

// ============================================================
//  rpnc  (expression evaluator)
// ============================================================
class rpnc
{
public:
    std::unordered_map<std::string, std::string> T;   // symbol table
    std::deque<std::string> S;                        // RPN stack
    bool dbg = false;

    void setv(const std::string& nm, const std::string& vl)
    {
        if (nm.empty()) throw std::runtime_error("var nm is empty!");
        if (vl.empty()) throw std::runtime_error("var val is empty!");
        T[nm] = vl;
    }

    rpnc() = default;

    std::string eval(const std::string& xp)
    {
        parsrpn(spacechop(xp));
        if (S.empty())
        {
            throw std::runtime_error("rpnc::eval – stack is empty");
        }

        std::string result = S.back();
        S.pop_back();
        return result;
    }

    static std::vector<std::string> spacechop(const std::string& s)
    {
        std::vector<std::string> tokens;
        std::istringstream iss(s);
        std::string tok;
        while (iss >> tok)
        {
            tokens.push_back(tok);
        }
        return tokens;
    }

    void parsrpn(const std::vector<std::string>& ar)
    {
        for (const auto& el : ar)
        {
            if (el == "+")
            {
                float a2 = std::stof(S.back()); S.pop_back();
                float a1 = std::stof(S.back()); S.pop_back();
                float res = a1 + a2;
                if (dbg) std::cout << a1 << " " << a2 << " + = " << res << "\n";
                S.push_back(std::to_string(res));
            }
            else if (el == "*")
            {
                float a2 = std::stof(S.back()); S.pop_back();
                float a1 = std::stof(S.back()); S.pop_back();
                float res = a1 * a2;
                if (dbg) std::cout << a1 << " " << a2 << " * = " << res << "\n";
                S.push_back(std::to_string(res));
            }
            else if (el == "/")
            {
                float a2 = std::stof(S.back()); S.pop_back();
                float a1 = std::stof(S.back()); S.pop_back();
                float res = a1 / a2;
                if (dbg) std::cout << a1 << " " << a2 << " / = " << res << "\n";
                S.push_back(std::to_string(res));
            }
            else if (el == "-")
            {
                float a2 = std::stof(S.back()); S.pop_back();
                float a1 = std::stof(S.back()); S.pop_back();
                float res = a1 - a2;
                if (dbg) std::cout << a1 << " " << a2 << " - = " << res << "\n";
                S.push_back(std::to_string(res));
            }
            else if (T.count(el))
            {
                // recursive substitution of a named expression
                parsrpn(spacechop(T[el]));
            }
            else
            {
                // literal number or unresolved token
                S.push_back(el);
            }
        }
    }
};

// ============================================================
//  vyAkaraNa  (parametric grammar)
// ============================================================
class vyAkaraNa
{
public:
    rpnc C;

    // now follow a bunch of maps
    // rule name → production string
    std::unordered_map<std::string, std::string> G;
    // rule name → list of formal parameter names
    std::unordered_map<std::string, std::vector<std::string>> A;
    // rule name → symbol table (param → value)
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> T;

    // current production string
    std::string _P;

    static bool isAlpha(char c)
    {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    void reval()
    {
        // NONSYM -- letter --> SYMNM
        // SYMNM  -- (      --> ARGLST
        // ARGLST -- )      --> NONSYM
        std::string state = "NONSYM";
        std::string symbuf;
        std::string argbuf;
        std::string sb;
        std::string argexp;

        for (size_t i = 0; i < _P.size(); ++i)
        {
            char c = _P[i];

            if (state == "NONSYM")
            {
                if (!isAlpha(c))
                {
                    sb += c;
                } else
                {
                    symbuf += c;
                    state = "SYMNM";
                }
            }
            else if (state == "SYMNM")
            {
                if (c == '(')
                {
                    state = "ARGLST";
                } else
                {
                    symbuf += c;
                }
            }
            else if (state == "ARGLST")
            {
                if (c == ')')
                {
                    std::string sym = symbuf;
                    symbuf.clear();

                    if (G.count(sym))
                    {                 // module
                        // split argument list
                        std::vector<std::string> _ar;
                        {
                            std::stringstream ss(argbuf);
                            std::string item;
                            while (std::getline(ss, item, ','))
                            {
                                _ar.push_back(item);
                            }
                        }

                        const auto& symargs = A[sym];
                        auto& _st = T[sym];

                        for (size_t j = 0; j < _ar.size() && j < symargs.size(); ++j)
                        {
                            _st[symargs[j]] = _ar[j];
                        }

                        std::string tmp = G[sym];

                        // substitute formal parameters inside the production
                        std::string st2 = "MODNM";
                        argexp.clear();

                        for (size_t j = 0; j < tmp.size(); ++j)
                        {
                            char tc = tmp[j];

                            if (st2 == "MODNM")
                            {
                                if (tc == '(')
                                {
                                    st2 = "ARGV";
                                }
                                sb += tc;
                            }
                            else if (st2 == "ARGV")
                            {
                                if (tc == ',')
                                {
                                    C.T = _st;                 // bind symbol table
                                    sb += C.eval(argexp);
                                    argexp.clear();
                                    sb += tc;
                                }
                                else if (tc == ')')
                                {
                                    C.T = _st;
                                    sb += C.eval(argexp);
                                    argexp.clear();
                                    sb += tc;
                                    st2 = "MODNM";
                                }
                                else
                                {
                                    argexp += tc;
                                }
                            }
                        }
                    }
                    else
                    {                              // external function – leave as-is
                        sb += sym + "(" + argbuf + ")";
                    }

                    argbuf.clear();
                    state = "NONSYM";
                }
                else
                {
                    argbuf += c;
                }
            }
        }

        _P = sb;
    }

    void reset()
    {
        if (G.count("P"))
        {
            _P = G["P"];
        }
    }

    void evalrules()
    {
        if (_P.empty())
        {
            throw std::runtime_error("_P is empty, meaning P(), the mUla rule, appears to not exist!");
        }
        reval();
    }

    void addrule(const std::string& l, const std::string& r)
    {
        size_t i = 0;
        while (i < l.size() && l[i] != '(') ++i;
        if (i == l.size()) {
            throw std::runtime_error("could not find '('");
        }

        std::string lnm = l.substr(0, i);
        ++i;
        size_t argbeg = i;

        while (i < l.size() && l[i] != ')') ++i;
        if (i == l.size())
        {
            throw std::runtime_error("could not find ')'");
        }

        std::string sarg = l.substr(argbeg, i - argbeg);

        std::vector<std::string> aa;
        {
            std::stringstream ss(sarg);
            std::string item;
            while (std::getline(ss, item, ',')) aa.push_back(item);
        }

        A[lnm] = aa;
        G[lnm] = r;
        T[lnm] = {};                    // empty symbol table for this rule

        if (lnm == "P")
        {
            _P = r;                     // axiom / mUla rule
        }
    }

    void lsrules() const
    {
        for (const auto& [k, v] : G)
        {
            std::cout << k << " -> " << v << "\n";
        }
        std::cout << "_P -> " << _P << "\n";
    }

    vyAkaraNa() = default;
};
