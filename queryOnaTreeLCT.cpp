// SPOJ QTREE - Query on a tree
// Solución con Link-Cut Tree (árboles splay como árboles auxiliares).
//
// Modelado: cada arista se vuelve un nodo auxiliar.
//   Nodos 1..n           -> vértices del árbol original (valor = NEG, no aportan al máximo)
//   Nodos n+1..n+(n-1)   -> la arista i es el nodo n+i (valor = peso de la arista)
//   La arista i = (a, b) queda representada como el camino  a - (n+i) - b.
//
// ¿Por qué no guardar el peso en el vértice hijo, como en HLD?
//   make_root(x) invierte el camino raíz..x, y con eso cambia quién es "padre" y quién
//   es "hijo" en las aristas de ese camino. Si el peso estuviera en el hijo, tras un
//   make_root quedaría guardado en el vértice equivocado. Con la arista como nodo
//   propio, su peso no depende de la orientación del árbol.
//
// Operaciones:
//   QUERY a b  -> make_root(a); access(b); splay(b); respuesta = mx[b]
//                 (tras esto, el árbol splay de b contiene exactamente el camino a..b)
//   CHANGE i t -> splay(n+i); val = t; recalcular mx del nodo

#include <iostream>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN = 10005;
const int MAXV = 2 * MAXN;   // n vértices + (n-1) nodos arista
const int NEG = INT_MIN;     // neutro del máximo

int ch[MAXV][2];   // hijos en el árbol splay (0 = nulo)
int fa[MAXV];      // padre en el splay, o "path-parent" si el nodo es raíz de su splay
int val[MAXV];     // valor propio del nodo
int mx[MAXV];      // máximo del subárbol splay (= máximo del segmento de camino que representa)
bool rev[MAXV];    // inversión perezosa pendiente (lazy) para make_root
int stk[MAXV];

// x es raíz de su árbol splay si su padre no lo tiene como hijo
// (es decir, fa[x] es un path-parent o 0).
inline bool isRoot(int x) {
    int p = fa[x];
    return ch[p][0] != x && ch[p][1] != x;
}

inline void pull(int x) {
    mx[x] = max(val[x], max(mx[ch[x][0]], mx[ch[x][1]]));
}

inline void applyRev(int x) {
    if (!x) return;
    swap(ch[x][0], ch[x][1]);
    rev[x] ^= 1;
}

inline void push(int x) {
    if (rev[x]) {
        applyRev(ch[x][0]);
        applyRev(ch[x][1]);
        rev[x] = 0;
    }
}

void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    if (!isRoot(y)) ch[z][ch[z][1] == y] = x;   // si y no era raíz, x toma su lugar
    fa[x] = z;                                  // si lo era, x hereda el path-parent
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    pull(y);
    pull(x);
}

void splay(int x) {
    // Bajar las inversiones pendientes desde la raíz del splay hasta x.
    int top = 0, y = x;
    stk[top++] = y;
    while (!isRoot(y)) {
        y = fa[y];
        stk[top++] = y;
    }
    while (top) push(stk[--top]);

    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y)) {
            // zig-zig -> rotar y primero; zig-zag -> rotar x dos veces
            rotate(((ch[y][0] == x) ^ (ch[z][0] == y)) ? x : y);
        }
        rotate(x);
    }
}

// Deja en un mismo árbol splay el camino preferido raíz..x (y nada más abajo de x).
void access(int x) {
    for (int last = 0; x; last = x, x = fa[x]) {
        splay(x);
        ch[x][1] = last;
        pull(x);
    }
}

// Convierte a x en la raíz del árbol representado.
void makeRoot(int x) {
    access(x);
    splay(x);
    applyRev(x);
}

// Une x e y (deben estar en árboles distintos).
void link(int x, int y) {
    makeRoot(x);
    fa[x] = y;
}

int queryPath(int a, int b) {
    if (a == b) return 0;   // camino sin aristas (mismo criterio que la versión HLD)
    makeRoot(a);
    access(b);
    splay(b);
    return mx[b];
}

void changeEdge(int e, int t) {
    // Tras splay(e), e es raíz de su árbol splay: ningún otro agregado lo incluye
    // (los path-parent no cuentan para mx), así que basta con recalcular e.
    splay(e);
    val[e] = t;
    pull(e);
}

void solve() {
    int n;
    cin >> n;

    int total = 2 * n - 1;
    for (int i = 0; i <= total; ++i) {
        ch[i][0] = ch[i][1] = fa[i] = 0;
        rev[i] = 0;
        val[i] = mx[i] = NEG;
    }

    for (int i = 1; i < n; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        int e = n + i;
        val[e] = mx[e] = c;
        link(e, a);   // a - e
        link(b, e);   // a - e - b
    }

    string cmd;
    while (cin >> cmd && cmd != "DONE") {
        int a, b;
        cin >> a >> b;
        if (cmd[0] == 'Q') {
            cout << queryPath(a, b) << '\n';
        } else {
            changeEdge(n + a, b);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}
