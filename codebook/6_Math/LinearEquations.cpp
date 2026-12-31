template <typename T> // T: + - * / and == T()
struct matrix { // m variables, n equations
  int n, m, dim, pv[MAXN];
  bool fixed[MAXN];
  T M[MAXN][MAXN + 1], sol[MAXN + 1],
    basis[MAXN][MAXN + 1];
  int solve() { // -1: inconsistent, else dim of
    dim = m; // the solution space
    FOR (j, 0, m - 1)
      fixed[j] = 0, sol[j] = T(), fill_n(basis[j], m, T());
    FOR (i, 0, n - 1) {
      int &p = pv[i] = 0;
      while (p < m && M[i][p] == T()) p++;
      if (p == m) {
        if (!(M[i][m] == T())) return dim = -1;
        continue;
      }
      T x = M[i][p];
      FOR (k, p, m) M[i][k] = M[i][k] / x;
      FOR (j, 0, n - 1) if (j != i && !(M[j][p] == T())) {
        T t = -M[j][p];
        FOR (k, p, m) M[j][k] = M[j][k] + t * M[i][k];
      }
      dim--, fixed[p] = 1;
    }
    FOR (i, 0, n - 1) if (pv[i] < m) {
      sol[pv[i]] = M[i][m];
      for (int j = 0, k = 0; j < m; j++)
        if (!fixed[j]) basis[k++][pv[i]] = -M[i][j];
    }
    for (int j = 0, k = 0; j < m; j++)
      if (!fixed[j]) basis[k++][j] = 1;
    return dim;
  }
};
