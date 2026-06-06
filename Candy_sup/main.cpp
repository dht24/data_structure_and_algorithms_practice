#include <iostream>

using namespace std;

// 数组模拟双链表。编号到 10^7，所以开 10000005 大小
struct Node
{
    int pre = 0;
    int nxt = 0;
    bool exists = false;
};

// 全局数组，防止栈溢出
Node nodes[10000005];
int head = 0, tail = 0, total_sz = 0;
bool is_reversed = false;

// 物理连接两个节点 u -> v
void link(int u, int v)
{
    if (u != 0)
        nodes[u].nxt = v;
    if (v != 0)
        nodes[v].pre = u;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int m;
    if (!(cin >> m))
        return 0;

    while (m--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x, y;
            cin >> x >> y;
            nodes[x].exists = true;
            total_sz++;
            if (total_sz == 1)
            {
                head = tail = x;
                nodes[x].pre = nodes[x].nxt = 0;
            }
            else if (y == 0)
            {
                // 插入到逻辑最左边
                if (!is_reversed)
                {
                    link(0, x);
                    link(x, head);
                    head = x;
                }
                else
                {
                    link(tail, x);
                    link(x, 0);
                    tail = x;
                }
            }
            else
            {
                // 插入到 y 的逻辑右边
                if (!is_reversed)
                {
                    int z = nodes[y].nxt;
                    link(y, x);
                    link(x, z);
                    if (y == tail)
                        tail = x;
                }
                else
                {
                    int z = nodes[y].pre;
                    link(z, x);
                    link(x, y);
                    if (y == head)
                        head = x;
                }
            }
        }
        else if (op == 2)
        {
            int x;
            cin >> x;
            if (!nodes[x].exists)
                continue;
            int p = nodes[x].pre, n = nodes[x].nxt;
            if (x == head)
                head = n;
            if (x == tail)
                tail = p;
            link(p, n);
            nodes[x].exists = false;
            nodes[x].pre = nodes[x].nxt = 0;
            total_sz--;
        }
        else if (op == 3)
        {
            int x;
            cin >> x;
            cout << (nodes[x].exists ? 1 : 0) << " \n";
        }
        else if (op == 4)
        {
            cout << total_sz << " \n";
        }
        else if (op == 5)
        {
            if (!is_reversed)
            {
                for (int cur = head; cur != 0; cur = nodes[cur].nxt)
                {
                    cout << cur << " ";
                }
            }
            else
            {
                for (int cur = tail; cur != 0; cur = nodes[cur].pre)
                {
                    cout << cur << " ";
                }
            }
            cout << "\n";
        }
        else if (op == 6)
        {
            int x;
            cin >> x;
            int res = 0;
            if (x == 0)
            {
                res = is_reversed ? tail : head;
            }
            else
            {
                res = is_reversed ? nodes[x].pre : nodes[x].nxt;
            }
            cout << res << " \n";
        }
        else if (op == 7)
        {
            int cur = head;
            while (cur != 0)
            {
                int next_node = nodes[cur].nxt;
                nodes[cur].exists = false;
                nodes[cur].pre = nodes[cur].nxt = 0;
                cur = next_node;
            }
            head = tail = total_sz = 0;
            is_reversed = false;
        }
        else if (op == 8)
        {
            is_reversed = !is_reversed;
        }
    }

    return 0;
}