#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include "CNum4PrimChk.h"

static bool CNum4PrimChk_doTrialSqrt(int n);
static bool CNum4PrimChk_doTrialWheel(int n);
static bool CNum4PrimChk_doTrialFermat(int n);
static bool CNum4PrimChk_doTrialMr(int n);

static bool isPrim(int n, int* p, int cnt);
static bool isDiv(int n, int* p, int cnt);
static int gcd(int x, int y);
static int getRandom(int min, int max);
static int pow_mod(int a, int n, int m);

static CNum4PrimChk _cCNum4PrimChk = {
    .FP_trialSqrt = CNum4PrimChk_doTrialSqrt,
    .FP_trialWheel = CNum4PrimChk_doTrialWheel,
    .FP_trialFermat = CNum4PrimChk_doTrialFermat,
    .FP_trialMr  = CNum4PrimChk_doTrialMr,
};
/**************************************/
/* InterFface部                       */
/**************************************/
/**************************************/
/* Class部                            */
/**************************************/
bool CNum4PrimChk_trialSqrt(int n) {
    return _cCNum4PrimChk.FP_trialSqrt(n);
}
bool CNum4PrimChk_trialWheel(int n)
{
    return _cCNum4PrimChk.FP_trialWheel(n);
}
bool CNum4PrimChk_trialFermat(int n)
{
    return _cCNum4PrimChk.FP_trialFermat(n);
}
bool CNum4PrimChk_trialMr(int n)
{
    return _cCNum4PrimChk.FP_trialFermat(n);
}

/**************************************/
/* 処理実行部                          */
/**************************************/
// ひたすら割る(偶数は飛ばし、探索範囲をsqrt(n)に絞る)
static bool CNum4PrimChk_doTrialSqrt(int n)
{
    double root = sqrt(n);
    int p[] = {2};

    if(isPrim(n, p, 1)) return true;
    if(isDiv(n, p, 1))  return false;

    int i = 3;

    while(i < root + 1) {
        if(0 == n % i) return false;
        i += 2;
    }
    return true;
}
// Wheel factorizationによる素数判定
//  {2,3,5}が既知の素数であるとし、i=7から探索をはじめる
static bool CNum4PrimChk_doTrialWheel(int n)
{
    double root = sqrt(n);
    int p[] = {2, 3, 5};
    int wheel[] = {4, 2, 4, 2, 4, 6, 2, 6};

    if(isPrim(n, p, 3)) return true;
    if(isDiv(n, p, 3))  return false;

    int i = 7;
    int c = 0;

    while(i < root + 1) {
        if(0 == n % i) return false;
        i += wheel[c % 8];
        c++;        
    }    
    return true;
}
// ASK素数判定法
static bool CNum4PrimChk_doTrialAKS(int n)
{
    int a;

    // step 1
    if(isPerfectPower(n)) return false;
    // step 2
    int r = enoughOrderModulo(n);
    // step 3
    for(a = 2; a <= 5; a++) {
        if(0 == (n % a)) return false;
    }
    // step 4
    if(n <= r) return true;
    // step 5
    int w = sqrt(tortient(r)) * log(n) + 1;
    for(a = 1; a <= w; a++) {
        if(!isCongruent(a, n, r)) return false;
    }
    // step 6
    return true;
}
// フェルマーテスト
static bool CNum4PrimChk_doTrialFermat(int n)
{
    int p[] = {2};
    int k;

    if(isPrim(n, p, 1)) return true;
    if(isDiv(n, p, 1))  return false;
    for(k = 0; k < 100; k++) {
        int a = getRandom(2, n-1);

        if (1 != gcd(n, a)) { return false; }
        if (1 != pow_mod(a, n-1, n)) { return false; }
    }
    return true;
}
// ミラーラビン素数判定
static bool CNum4PrimChk_doTrialMr(int n)
{
    int p[] = {2};
    int d = n - 1;
    int s = 0;
    int i;

    if(isPrim(n, p, 1)) {return true;}
    if(n & 1 == 0) {return false; }
    while(0 == (d & 1)) {
        s +=1;
        d >>= 1;
    }
    int a = getRandom(1, n-1);

    if(1 != pow_mod(a, d, n)) { return true;}
    for(i = 0; i <= s; i++) {
        int w = pow(2, i) * d;

        if(n-1 == pow_mod(a, w, n)) {
            return true;
        }
    }
    return false;
}

static bool isPrim(int n, int* p, int cnt)
{
    bool ret = false;
    int i;

    for(i = 0; i < cnt; i++) {
        if (n == p[i]) ret = true;
    }
    return ret;
}
static bool isDiv(int n, int* p, int cnt)
{
    int i;
    bool ret = false;

    for(i = 0; i < cnt; i++) {
        if (0 == n % p[i]) ret = true;
    }
    return ret;
}

// 最大公約数を求める関数
static int gcd(int x, int y)
{
    int r;

    if(0 == x || 0 == y){ return 0; }
    // ユーグリッドの互除法
    while(0 != (r = x % y)) {
        x = y;
        y = r;
    }
    return y;
}
// 範囲乱数
static int getRandom(int min, int max)
{
    return rand() % (max - min + 1) + min;
}
// A^N mod M
static int pow_mod(int a, int n, int m)
{
    int res = 1 % m;

    a %= m;
    while(n) {
        if(n & 1) {res = (res * a) % m; }
        a = (a * a) % m;
        n >>= 1;
    }
    return res;
}

