/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: Неявный ключ: позиция с нуля. Значения до $10^9$ включительно,
 * повторы допустимы.
 * \texttt{insert} добавляет в конец. Минимум и разворот на $[l,r]$
 * включают обе границы. Копируй отдельно от дерева по явному ключу.
 * Usage: node* t = nullptr; t = insert(t, 7);
 * Reverse(t, l, r); int mn = GetMin(t, l, r);
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once
struct node {
    int val, priority, len, min;
    bool rev;
    node* left, * right;
    node(int n) {
        val = n; min = n; len = 1;
        rev = 0;
        priority = rand();
        left = nullptr; right = nullptr;
    }
};
void push(node* &tree) {
    if (tree == nullptr) {
        return;
    }
    if (tree->rev == 0) return;
    swap(tree->left, tree->right);
    if (tree->left != nullptr) {
        tree->left->rev ^= 1;
    }
    if (tree->right != nullptr) {
        tree->right->rev ^= 1;
    }
    tree->rev = 0;
}
void print(node* tree) {
    if (!tree) return;
    push(tree);
    print(tree->left);
    //cout << tree->val << " ";
    print(tree->right);
}
int get_min(node* tree) {
    if (!tree) return 1e9;
    return tree->min;
}
int get_len(node* tree) {
    if (!tree) return 0;
    return tree->len;
}
void update(node* tree) {
    tree->len = get_len(tree->left) + get_len(tree->right) + 1;
    tree->min = min(tree->val, min(get_min(tree->left), get_min(tree->right)));
}
pair<node*, node*> split(node* tree, int x) {
    if (tree == nullptr) return{ nullptr, nullptr };
    int sz = get_len(tree->left) + 1;
    if (x >= sz) {
        push(tree->right);
        pair<node*, node*> t = split(tree->right, x - sz);
        tree->right = t.first;
        update(tree);
        return { tree, t.second };
    } else {
        push(tree->left);
        pair<node*, node*> t = split(tree->left, x);
        tree->left = t.second;
        update(tree);
        return { t.first, tree };
    }
}
node* merge(node* l, node* r) {
    if (!l) return r;
    if (!r) return l;

    if (l->priority > r->priority) {
        push(l->right);
        l->right = merge(l->right, r);
        update(l);
        return l;
    } else {
        push(r->left);
        r->left = merge(l, r->left);
        update(r);
        return r;
    }
}
node* insert(node* tree, int x) {
    node* newNode = new node(x);
    return merge(tree, newNode);
}
int GetMin(node* &tree, int l, int r) {
    pair<node*, node*> t = split(tree, l);
    pair<node*, node*> t1 = split(t.second, r - l + 1);
    //print(t1.first); cout << "\n";
    int ans = get_min(t1.first);
    tree = merge(t.first, merge(t1.first, t1.second));
    return ans;
}
void Reverse(node* &tree, int l, int r) {
    pair<node*, node*> t = split(tree, l);
    pair<node*, node*> t1 = split(t.second, r - l + 1);
    t1.first->rev ^= 1;
    push(t1.first);
    tree = merge(t.first, merge(t1.first, t1.second));
    push(tree);
}
