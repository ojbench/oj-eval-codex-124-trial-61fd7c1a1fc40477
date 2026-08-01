#include <bits/stdc++.h>
using namespace std;

class FastScanner {
public:
    FastScanner() : idx_(0), size_(0) {}

    template <typename T>
    bool readInt(T &out) {
        char c;
        T sign = 1;
        T value = 0;
        c = nextChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = nextChar();
            if (!c) return false;
        }
        if (c == '-') {
            sign = -1;
            c = nextChar();
        }
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = nextChar();
        }
        out = value * sign;
        return true;
    }

private:
    static constexpr size_t kBufferSize = 1 << 16;
    char buffer_[kBufferSize];
    size_t idx_;
    size_t size_;

    char nextChar() {
        if (idx_ >= size_) {
            size_ = fread(buffer_, 1, kBufferSize, stdin);
            idx_ = 0;
            if (size_ == 0) return 0;
        }
        return buffer_[idx_++];
    }
};

class FastOutput {
public:
    void pushChar(char c) { buffer_.push_back(c); }
    void pushYesNo(bool ok) { buffer_.push_back(ok ? 'T' : 'N'); buffer_.push_back('\n'); }
    ~FastOutput() { fwrite(buffer_.data(), 1, buffer_.size(), stdout); }

private:
    string buffer_;
};

struct SegmentTree {
    int n;
    vector<int> mn;
    vector<int> lazy;

    explicit SegmentTree(int size, int initial) : n(size), mn(4 * size + 5, initial), lazy(4 * size + 5, 0) {}

    void apply(int node, int delta) {
        mn[node] += delta;
        lazy[node] += delta;
    }

    void push(int node) {
        if (lazy[node] != 0) {
            apply(node << 1, lazy[node]);
            apply(node << 1 | 1, lazy[node]);
            lazy[node] = 0;
        }
    }

    void update(int node, int left, int right, int ql, int qr, int delta) {
        if (ql <= left && right <= qr) {
            apply(node, delta);
            return;
        }
        push(node);
        int mid = (left + right) >> 1;
        if (ql <= mid) update(node << 1, left, mid, ql, qr, delta);
        if (qr > mid) update(node << 1 | 1, mid + 1, right, ql, qr, delta);
        mn[node] = min(mn[node << 1], mn[node << 1 | 1]);
    }

    int queryMin(int node, int left, int right, int ql, int qr) {
        if (ql <= left && right <= qr) return mn[node];
        push(node);
        int mid = (left + right) >> 1;
        int result = INT_MAX;
        if (ql <= mid) result = min(result, queryMin(node << 1, left, mid, ql, qr));
        if (qr > mid) result = min(result, queryMin(node << 1 | 1, mid + 1, right, ql, qr));
        return result;
    }
};

int main() {
    FastScanner scanner;
    FastOutput output;

    int x, k, p;
    if (!scanner.readInt(x)) return 0;
    scanner.readInt(k);
    scanner.readInt(p);

    int segments = max(0, x - 1);
    SegmentTree tree(max(1, segments), k);

    for (int i = 0; i < p; ++i) {
        int u, v, n;
        scanner.readInt(u);
        scanner.readInt(v);
        scanner.readInt(n);
        if (u >= v) {
            output.pushYesNo(true);
            continue;
        }
        int left = u;
        int right = v - 1;
        int currentMin = tree.queryMin(1, 1, segments, left, right);
        if (currentMin >= n) {
            tree.update(1, 1, segments, left, right, -n);
            output.pushYesNo(true);
        } else {
            output.pushYesNo(false);
        }
    }

    return 0;
}
