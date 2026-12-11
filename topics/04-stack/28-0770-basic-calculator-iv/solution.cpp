/*
 * 0770. Basic Calculator IV  |  Hard  |  Stack
 * Link: https://leetcode.com/problems/basic-calculator-iv/
 *
 * Problem: Simplify an expression with integers, variables, + - * and parentheses,
 *          substituting known variables. Output terms sorted by degree desc, then
 *          lexicographically; constant last; zero terms omitted.
 *
 * Examples:
 *   "e + 8 - a + 5", e=1                                  -> ["-1*a","14"]
 *   "e - 8 + temperature - pressure", e=1, temperature=12 -> ["-1*pressure","5"]
 *   "(e + 8) * (e - 8)"                                   -> ["1*e*e","-64"]
 *   "7 - 7"                                               -> []
 *   "a * b * c + b * a * c * 4"                           -> ["5*a*b*c"]
 *
 * Approaches:
 *   1. Recursive descent with polynomials                  time grows with term count
 *   2. Operator / operand stacks with polynomials  ⭐      same, O(terms) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Poly = map<vector<string>, long long>;            // sorted variable list -> coefficient

Poly add(const Poly& p, const Poly& q, int sign = 1) {
    Poly r = p;
    for (auto& [k, c] : q) r[k] += sign * c;
    return r;
}

Poly mul(const Poly& p, const Poly& q) {
    Poly r;
    for (auto& [k1, c1] : p)
        for (auto& [k2, c2] : q) {
            vector<string> k = k1;
            k.insert(k.end(), k2.begin(), k2.end());
            sort(k.begin(), k.end());                     // canonical key: a*b == b*a
            r[k] += c1 * c2;
        }
    return r;
}

vector<string> tokenize(const string& e) {
    vector<string> t;
    for (size_t i = 0; i < e.size();) {
        if (e[i] == ' ') { i++; continue; }
        if (isalnum(e[i])) {
            size_t j = i;
            while (j < e.size() && isalnum(e[j])) j++;
            t.push_back(e.substr(i, j - i));
            i = j;
        } else t.push_back(string(1, e[i++]));            // ( ) + - *
    }
    return t;
}

Poly atom(const string& tok, const unordered_map<string, int>& env) {
    if (isdigit(tok[0])) return {{{}, stoll(tok)}};
    auto it = env.find(tok);                              // find, not [], to avoid inserting
    if (it != env.end()) return {{{}, it->second}};
    return {{{tok}, 1}};
}

vector<string> fmt(const Poly& p) {
    vector<pair<vector<string>, long long>> terms;
    for (auto& [k, c] : p)
        if (c) terms.push_back({k, c});
    sort(terms.begin(), terms.end(), [](auto& a, auto& b) {
        if (a.first.size() != b.first.size()) return a.first.size() > b.first.size();   // degree desc
        return a.first < b.first;
    });
    vector<string> out;
    for (auto& [k, c] : terms) {
        string s = to_string(c);
        for (auto& v : k) s += "*" + v;
        out.push_back(s);
    }
    return out;
}

unordered_map<string, int> makeEnv(const vector<string>& vars, const vector<int>& ints) {
    unordered_map<string, int> env;
    for (size_t i = 0; i < vars.size(); i++) env[vars[i]] = ints[i];
    return env;
}

// ---------- Approach 1: Recursive Descent with Polynomials ----------
struct Parser {
    vector<string> t;
    size_t pos = 0;
    unordered_map<string, int> env;
    bool at(const string& s) { return pos < t.size() && t[pos] == s; }
    Poly expr() {
        Poly p = term();
        while (at("+") || at("-")) {
            int sign = t[pos++] == "+" ? 1 : -1;
            p = add(p, term(), sign);
        }
        return p;
    }
    Poly term() {
        Poly p = factor();
        while (at("*")) { pos++; p = mul(p, factor()); }
        return p;
    }
    Poly factor() {
        string tok = t[pos++];
        if (tok == "(") { Poly p = expr(); pos++; return p; }   // skip ')'
        return atom(tok, env);
    }
};

vector<string> basicCalculatorIVRD(const string& e, const vector<string>& vars, const vector<int>& ints) {
    Parser p{tokenize(e), 0, makeEnv(vars, ints)};
    return fmt(p.expr());
}

// ---------- Approach 2: Operator / Operand Stacks with Polynomials ⭐ ----------
vector<string> basicCalculatorIV(const string& expression, const vector<string>& evalvars, const vector<int>& evalints) {
    auto env = makeEnv(evalvars, evalints);
    auto prec = [](const string& op) { return op == "*" ? 2 : 1; };
    vector<Poly> vals;
    vector<string> ops;
    auto apply = [&]() {
        string op = ops.back(); ops.pop_back();
        Poly b = vals.back(); vals.pop_back();
        Poly a = vals.back(); vals.pop_back();
        vals.push_back(op == "*" ? mul(a, b) : add(a, b, op == "+" ? 1 : -1));
    };
    for (auto& tok : tokenize(expression)) {
        if (tok == "(") ops.push_back(tok);
        else if (tok == ")") {
            while (ops.back() != "(") apply();
            ops.pop_back();
        } else if (tok == "+" || tok == "-" || tok == "*") {
            while (!ops.empty() && ops.back() != "(" && prec(ops.back()) >= prec(tok)) apply();   // left-assoc
            ops.push_back(tok);
        } else vals.push_back(atom(tok, env));
    }
    while (!ops.empty()) apply();
    return vals.empty() ? vector<string>{} : fmt(vals.back());
}

// ---------- Driver ----------
string show(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",\"" : "\"") + v[i] + "\"";
    return s + "]";
}

int main() {
    vector<tuple<string, vector<string>, vector<int>>> tests = {
        {"e + 8 - a + 5", {"e"}, {1}},
        {"e - 8 + temperature - pressure", {"e", "temperature"}, {1, 12}},
        {"(e + 8) * (e - 8)", {}, {}},
        {"7 - 7", {}, {}},
        {"a * b * c + b * a * c * 4", {}, {}}};
    for (auto& [e, vs, xs] : tests) {
        cout << "descent: " << show(basicCalculatorIVRD(e, vs, xs)) << "\n";
        cout << "stacks : " << show(basicCalculatorIV(e, vs, xs)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map<vector<string>, long long> works because vector has a lexicographic operator<.
 * - {{{}, 5}} builds a one-entry map whose key is an empty vector (the constant term).
 * - env.find(tok) avoids unordered_map::operator[] inserting unknown variables.
 * - A custom sort lambda orders by degree desc, then by the variable list.
 */
