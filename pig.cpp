
#include <bits/stdc++.h>
using namespace std;
// #define DEBUG

#define P 8   // tao
#define K 1   // sha
#define D 2   // shan
#define F 3   // jue dou
#define N 4   // nan man
#define W 5   // wan jian
#define J 6   // wu xie
#define Z 7   // zhu ge

int top;
int n, m, FPnum;
int s[40005];
int z[3005], chart[1000];
int show[150], nextPig[150], prePig[150];
bool catchTop;

void HTHJL() {
	show[1] = 1;
	z['P'] = 8;
	z['K'] = 1;
	z['D'] = 2;
	z['F'] = 3;
	z['N'] = 4;
	z['W'] = 5;
	z['J'] = 6;
	z['Z'] = 7;
	chart[8] = 'P';
	chart[1] = 'K';
	chart[2] = 'D';
	chart[3] = 'F';
	chart[4] = 'N';
	chart[5] = 'W';
	chart[6] = 'J';
	chart[7] = 'Z';
}

int getStatus(int x);
void Mclear();
bool call(int num, int needKind, int nowEffect);
void AOE(int from, int need);
void useKill(int to, int from);
void Gameover(int winner);
void useDuel(int to, int from);
void nextone(int x);
void getCard(int x, int num);
void line();
void reset(int x);
int getTarget(int status, int x);

struct pigs {
	#define BAD 1
	#define GOOD 0
	#define MP 0   // zhu
	#define ZP 1   // zhong
	#define FP 2   // fan
	vector<int> handCard;
	bool haszg, kill, dead;
	int status, health, num;
	int now;

	void useCard(int x) {
		handCard.erase(handCard.begin() + x);
	}
	void throwCard(vector<int>::iterator it) {
		handCard.erase(it);
	}
	void cardClear() {
		handCard.clear();
		haszg = 0;
		now = 0;
	}
	void init(char st, int a[5]) {
		health = 4, haszg = 0, dead = 0;
		if (st == 'M')
			status = MP;
		if (st == 'F')
			status = FP;
		if (st == 'Z')
			status = ZP;
		for (int i = 1; i <= 4; i++)
			handCard.push_back(a[i]);
	}
	bool searchCard(int kind) {
		vector<int>::iterator it;
		for (it = handCard.begin(); it != handCard.end(); it++) {
			if (*it == kind) {
				throwCard(it);
				return 1;
			}
		}
		return 0;
	}
	void die(int from) {
		nextPig[prePig[num]] = nextPig[num];
		prePig[nextPig[num]] = prePig[num];
		dead = 1;
		handCard.clear();
		if (status == FP) {
			FPnum--;
			if (FPnum == 0) {
				Gameover(MP);
			}
			getCard(from, 3);
			reset(from);
		}
		if (status == ZP && getStatus(from) == MP) {
			Mclear();
		}
		if (status == MP) {
			Gameover(FP);
		}
	}
	void hurt(int from) {
		health--;
		if (health == 0) {
			if (searchCard(P))
				health++;
			else
				die(from);
		}
	}
	void turn() {
		kill = 0;
		getCard(num, 2);
		now = 0;
		while (now < (int)handCard.size()) {
			if (handCard[now] == P && health < 4) {
				useCard(now);
				health++;
				now = 0;
				continue;
			}
			if (handCard[now] == N) {
				useCard(now);
				AOE(num, K);
				now = 0;
				continue;
			}
			if (handCard[now] == W) {
				useCard(now);
				AOE(num, D);
				now = 0;
				continue;
			}
			if (handCard[now] == Z) {
				useCard(now);
				haszg = 1;
				now = 0;
				continue;
			}
			if (handCard[now] == K && (!kill || haszg)) {
				if (status == MP && (show[nextPig[num]] == 2 || show[nextPig[num]] == 3)) {
					useCard(now);
					kill = 1;
					useKill(nextPig[num], num);
					now = 0;
					continue;
				}
				if (status == ZP && (show[nextPig[num]] == 2)) {
					useCard(now);
					kill = 1;
					useKill(nextPig[num], num);
					now = 0;
					continue;
				}
				if (status == FP && show[nextPig[num]] == 1) {
					useCard(now);
					kill = 1;
					useKill(nextPig[num], num);
					now = 0;
					continue;
				}
			}
			if (handCard[now] == F) {
				int p = getTarget(status, num);
				if (p != -1) {
					useCard(now);
					useDuel(p, num);
					now = 0;
					continue;
				}
			}
			now++;
		}
		nextone(num);
	}
} pig[15];

bool call(int effecter, int num, int needKind, int nowEffect) {
	bool arrived = 1;
	for (int i = num; i != num || arrived; i = nextPig[i]) {
		if (i == num)
			arrived = 0;
		if (pig[i].status == ZP) {
			if (needKind == 1 && nowEffect == 0) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 1;
					return call(i, i, needKind, 1);
				}
			}
			if (needKind == 2 && nowEffect == 1) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 1;
					return call(i, i, needKind, 0);
				}
			}
		}
		if (pig[i].status == MP) {
			if (needKind == 1 && nowEffect == 0) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 1;
					return call(i, i, needKind, 1);
				}
			}
			if ((needKind == 2 || needKind == 3) && nowEffect == 1) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 1;
					return call(i, i, needKind, 0);
				}
			}
		}
		if (pig[i].status == FP) {
			if (needKind == 2 && nowEffect == 0) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 2;
					return call(i, i, needKind, 1);
				}
			}
			if (needKind == 1 && nowEffect == 1) {
				if (pig[i].searchCard(J)) {
					show[pig[i].num] = 2;
					return call(i, i, needKind, 0);
				}
			}
		}
	}
	return nowEffect;
}

void AOE(int from, int need) {
	for (int i = nextPig[from]; i != from; i = nextPig[i]) {
		if (call(i, from, show[i], 0))
			continue;
		if (!pig[i].searchCard(need)) {
			pig[i].hurt(from);
			if (pig[i].status == MP && show[from] == 0)
				show[from] = 3;
		}
	}
}

void Gameover(int winner) {
	if (winner == FP)
		cout << "FP" << endl;
	else
		cout << "MP" << endl;
	for (int i = 1; i <= n; i++) {
		if (pig[i].dead)
			printf("DEAD\n");
		else {
			if (pig[i].handCard.empty())
				printf("\n");
			else {
				printf("%c", chart[pig[i].handCard[0]]);
				for (int j = 1; j < (int)pig[i].handCard.size(); j++) {
					printf(" %c", chart[pig[i].handCard[j]]);
				}
				printf("\n");
			}
		}
	}
	exit(0);
}

void Mclear() {
	pig[1].cardClear();
}

int getStatus(int x) {
	return pig[x].status;
}

void useKill(int to, int from) {
	if (show[to] == 2) {
		show[from] = 1;
	}
	if (show[to] == 1) {
		show[from] = 2;
	}
	if (!pig[to].searchCard(D)) {
		pig[to].hurt(from);
	}
}

void useDuel(int to, int from) {
	if (show[to] == 2) {
		show[from] = 1;
	}
	else if (show[to] == 1) {
		show[from] = 2;
	}
	if (call(to, from, show[to], 0))
		return;
	int nowTurn = to;
	while (pig[nowTurn].searchCard(K) && (!(pig[from].status == MP && pig[to].status == ZP)))
		nowTurn = (nowTurn == to ? from : to);
	pig[nowTurn].hurt((nowTurn == to ? from : to));
}

void nextone(int x) {
	pig[nextPig[x]].turn();
}

void getCard(int x, int num) {
	for (int i = 1; i <= num; i++) {
		catchTop = (top == m);
		if (!catchTop)
			pig[x].handCard.push_back(s[top++]);
		else
			pig[x].handCard.push_back(s[top]);
	}
}

void reset(int x) {
	pig[x].now--;
}

int getTarget(int status, int x) {
	if (status == FP)
		return 1;
	for (int i = nextPig[x]; i != x; i = nextPig[i]) {
		if (status == MP && (show[i] == 2 || show[i] == 3))
			return i;
		if (status == ZP && show[i] == 2)
			return i;
	}
	return -1;
}

int main() {
	HTHJL();
	scanf("%d %d\n", &n, &m);
	for (int i = 1; i <= n; i++) {
		char c, d;
		scanf("%c%c", &c, &d);
		if (c == 'F')
			FPnum++;
		int a[5];
		for (int j = 1; j <= 4; j++) {
			char t;
			scanf(" %c", &t);
			a[j] = z[(int)t];
		}
		scanf("\n");
		pig[i].num = i;
		pig[i].init(c, a);
		nextPig[i] = (i % n) + 1;
		prePig[i] = (n + i - 1) % n;
	}
	nextPig[n] = 1;
	prePig[1] = n;
	for (int i = 1; i <= m; i++) {
		char c;
		scanf("%c ", &c);
		s[i] = z[(signed)c];
	}
	top = 1;
	pig[1].turn();
	return 0;
}