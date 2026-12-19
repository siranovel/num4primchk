#ifndef _CNum4PrimChk_H_
#define _CNum4PrimChk_H_
/**********************************************/
/* 構造体宣言                                 */
/**********************************************/
typedef struct _CNum4PrimChk CNum4PrimChk;

struct _CNum4PrimChk
{
    bool (*FP_trialSqrt)(int n);
    bool (*FP_trialWheel)(int n);
    bool (*FP_trialFermat)(int n);
    bool (*FP_trialMr)(int n);
};
/**********************************************/
/* definen宣言                                */
/**********************************************/
#define min(a,b) ((a) < (b)) ? (a) : (b))
#define max(a,b) ((a) < (b)) ? (b) : (a))
/**********************************************/
/* プロトタイプ宣言                           */
/**********************************************/
bool CNum4PrimChk_trialSqrt(int n);
bool CNum4PrimChk_trialWheel(int n);
bool CNum4PrimChk_trialFermat(int n);
bool CNum4PrimChk_trialMr(int n);

#endif

