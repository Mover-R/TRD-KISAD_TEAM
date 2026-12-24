/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: Явный ключ: множество чисел без повторов. После
 * \texttt{getsumLR} сумма ключей из $[l,r]$ лежит в глобальной переменной
 * \texttt{p}. Сохраняй корень. Ключ и $r$ строго меньше \texttt{INT\_MAX}.
 * Если сумма велика, замени
 * тип суммы, \texttt{getsum} и \texttt{p} на \texttt{ll}.
 * Usage: node* t = nullptr; t = insert(t, 7);
 * t = getsumLR(t, 5, 9); cout << p;
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once

struct node {
    int key, priority;
    int len, sum;
    node* left, * right;
    node(int n) {
        key = n; len = 1; sum = n;
        priority = rand();
        left = nullptr;
        right = nullptr;
    }
};
void print(node* tree) {
    if (tree == nullptr) return;
    print(tree->left);
    cout << tree->key << " ";
    print(tree->right);
}
int getsize(node* t) {
    if (t == nullptr) {
        return 0;
    }
    return t->len;
}
int getsum(node* t) {
    if (t == nullptr) return 0;
    return t->sum;
}
void update(node* t) {
    t->len = getsize(t->left) + getsize(t->right) + 1;
    t->sum = getsum(t->left) + getsum(t->right) + t->key;
}
pair<node*, node*> split(node* tree, int x) {
    if (tree == nullptr) return { nullptr, nullptr };
    if (tree->key < x) {
        pair<node*, node*> t = split(tree->right, x);
        tree->right = t.first;
        update(tree);
        return { tree, t.second };
    } else {
        pair<node*, node*> t = split(tree->left, x);
        tree->left = t.second;
        update(tree);
        return { t.first, tree };
    }
}
node* merge(node* l, node* r) {
    if (l == nullptr) return r;
    if (r == nullptr) return l;
    if (l->priority > r->priority) {
        l->right = merge(l->right, r);
        update(l);
        return l;
    } else {
        r->left = merge(l, r->left);
        update(r);
        return r;
    }
}
node* insert(node* tree, int x) {
    pair<node*, node*> t = split(tree, x);
    pair<node*, node*> t1 = split(t.second, x + 1);
    node* newNode = new node(x);
    //cout << t.first << " " << t.second << " ";
    return merge(merge(t.first, newNode), t1.second);
}
int p = 0;
node* getsumLR(node* tree, int l, int r) {
    pair<node*, node*> t1 = split(tree, l);
    //cout << "t1: "; print(t1.second); cout << "\n";
    pair<node*, node*> t2 = split(t1.second, r + 1);
    //cout << "t2: "; print(t2.first); cout << " " << getsum(t2.first) << "\n";
    p = getsum(t2.first);
    tree = merge(t1.first, merge(t2.first, t2.second));
    return tree;
}
