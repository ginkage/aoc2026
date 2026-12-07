#include "../lib.hpp"
#include <glpk.h>

int main() {
    string s;
    smatch linematch;
    const regex linerex1("(.*) is at (\\d+),(\\d+)");
    const regex linerex2("(.*) is (.*),(.*) from (.*)");
    const regex linerex3("(.*) is between (.*) and (.*)");

    glp_prob* lp = glp_create_prob();
    vector<int> ia = {0}, ja = {0};
    vector<double> ar = {0.0};
    vector<double> rhs_x, rhs_y;
    int row = 0;

    auto add_coeff = [&](int r, int c, double val) {
        ia.push_back(r); ja.push_back(c); ar.push_back(val);
    };

    while (getline(cin, s)) {
        row++;
        glp_add_rows(lp, 1);
        vec constant(0, 0);

        if (regex_match(s, linematch, linerex1) && linematch.size() == 4) {
            int id = remap(linematch[1].str()) + 1;
            int x = stol(linematch[2].str()), y = stol(linematch[3].str());
            add_coeff(row, id, 1);
            constant = { x, y };
        }
        else if (regex_match(s, linematch, linerex2) && linematch.size() == 5) {
            int id = remap(linematch[1].str()) + 1;
            int x = stol(linematch[2].str()), y = stol(linematch[3].str());
            int z = remap(linematch[4].str()) + 1;
            add_coeff(row, id, 1);
            add_coeff(row, z, -1);
            constant = { x, y };
        }
        else if (regex_match(s, linematch, linerex3) && linematch.size() == 4) {
            int id = remap(linematch[1].str()) + 1;
            int x = remap(linematch[2].str()) + 1;
            int y = remap(linematch[3].str()) + 1;
            add_coeff(row, id, 2);
            add_coeff(row, x, -1);
            add_coeff(row, y, -1);
        }

        rhs_x.push_back(constant[0]);
        rhs_y.push_back(constant[1]);
    }

    int num_vectors = names.size();
    int target = remap("X") + 1;

    glp_add_cols(lp, num_vectors);
    for (int i = 1; i <= num_vectors; ++i)
        glp_set_col_bnds(lp, i, GLP_FR, 0.0, 0.0);

    glp_load_matrix(lp, ar.size() - 1, ia.data(), ja.data(), ar.data());

    glp_smcp parm;
    glp_init_smcp(&parm);
    parm.msg_lev = GLP_MSG_ERR;

    for (int r = 1; r <= row; ++r)
        glp_set_row_bnds(lp, r, GLP_FX, rhs_x[r - 1], rhs_x[r - 1]);
    glp_simplex(lp, &parm);
    cout << glp_get_col_prim(lp, target) << ',';

    for (int r = 1; r <= row; ++r)
        glp_set_row_bnds(lp, r, GLP_FX, rhs_y[r - 1], rhs_y[r - 1]);
    glp_simplex(lp, &parm);
    cout << glp_get_col_prim(lp, target) << endl;

    glp_delete_prob(lp);

    return 0;
}

