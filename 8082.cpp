#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

int n, q;
vector<ll> arr, tree, lazy;

void init(int node, int start, int end) {
	if(start == end) {
		tree[node] = arr[start];
		return;
	}

	int mid = (start + end) / 2;
	init(node * 2, start, mid);
	init(node * 2 + 1, mid + 1, end);
	tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

void progagate(int node, int start, int end) {
	if(lazy[node] != 0) {
		tree[node] += (end - start + 1) * lazy[node];
		if(start != end) {
			lazy[node * 2] += lazy[node];
			lazy[node * 2 + 1] += lazy[node];
		}
		lazy[node] = 0;
	}
}

void update(int node, int start, int end, int left, int right, ll diff) {
	progagate(node, start, end);

	if(right < start || end < left) return;

	if(left <= start && end <= right) {
		tree[node] += (end - start + 1) * diff;
		if(start != end) {
			lazy[node * 2] += diff;
			lazy[node * 2 + 1] += diff;
		}
		return;
	}

	int mid = (start + end) / 2;
	update(node * 2, start, mid, left, right, diff);
	update(node * 2 + 1, mid + 1, end, left, right, diff);
	tree[node] = tree[node * 2] + tree[node * 2 + 1];
	tree[node] = tree[node * 2] + tree[node * 2 + 1];

}

ll query(int node, int start, int end, int left, int right) {
	progagate(node, start, end);

	if(right < start || end < left) return 0;
	if(left <= start && end <= right) return tree[node];

	int mid = (start + end) / 2;
	return query(node * 2, start, mid, left, right) + query(node * 2 + 1, mid + 1, end, left, right);
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
	cin >> n;

	arr.resize(n+1);
	tree.resize(n*4);
	lazy.resize(n*4, 0);

	for(int i = 1; i <= n; i++) {
		cin >> arr[i];
	}

	init(1, 1, n);

	cin >> q;

	for(int i = 0; i < q; i++) {
		int type, f, r;
		cin >> type >> f >> r;
		
		if(type == 1) {
			ll x; 
			cin >> x;
			update(1, 1, n, f, r, x);
		}
		else if(type == 2) {
			cout << query(1, 1, n, f, r) << '\n';
		}
	}

	return 0;
}
