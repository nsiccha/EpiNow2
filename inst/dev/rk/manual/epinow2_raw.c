/* Provide Declarations */
#include <stdint.h>
#include <math.h>
typedef unsigned char llvm_cbe_bool;

typedef uint64_t ConstantDoubleTy;
#ifndef _MSC_VER
#define __forceinline __attribute__((always_inline)) inline
#endif

#if defined(__GNUC__)
#define  __ATTRIBUTELIST__(x) __attribute__(x)
#else
#define  __ATTRIBUTELIST__(x)  
#endif

#ifdef _MSC_VER  /* Can only support "linkonce" vars with GCC */
#define __attribute__(X)
#endif

static __forceinline int llvm_fcmp_uno(double X, double Y) { return X != X || Y != Y; }
static __forceinline int llvm_fcmp_ugt(double X, double Y) { return X >  Y || llvm_fcmp_uno(X, Y); }
static __forceinline int llvm_fcmp_une(double X, double Y) { return X != Y; }
static __forceinline int llvm_fcmp_olt(double X, double Y) { return X <  Y; }
static __forceinline int llvm_fcmp_ogt(double X, double Y) { return X >  Y; }
static __forceinline int llvm_fcmp_oeq(double X, double Y) { return X == Y; }


/* Global Declarations */

/* Types Declarations */

/* Function definitions */

/* Types Definitions */

/* Global Variable Declarations */
extern uint32_t enzyme_dup;
extern uint32_t enzyme_const;

/* Function Declarations */
double rk_epinow2_density_raw(void* _1, uint64_t _2, void* _3, uint64_t _4) __ATTRIBUTELIST__((nothrow));
double exp(double _633) __ATTRIBUTELIST__((nothrow));
double fmax(double _634, double _635) __ATTRIBUTELIST__((nothrow));
void* malloc(uint64_t _636) __ATTRIBUTELIST__((nothrow, alloc_size(1)));
double log(double _637) __ATTRIBUTELIST__((nothrow));
double lgamma(double _638) __ATTRIBUTELIST__((nothrow));
void free(void* _639) __ATTRIBUTELIST__((nothrow));
void rk_epinow2_gradient_raw(void* _162, uint64_t _163, void* _164, uint64_t _165, void* _166);
void __enzyme_autodiff(void* _640, ...);
static void differk_epinow2_density_raw(void* _172, void* llvm_cbe__27_, uint64_t _173, void* _174, uint64_t _175, double llvm_cbe_differeturn) __ATTRIBUTELIST__((nothrow));
static inline void* __enzyme_exponentialallocation(void* llvm_cbe_ptr, uint64_t llvm_cbe_size, uint64_t llvm_cbe_tsize) __ATTRIBUTELIST__((always_inline, nothrow));
void* realloc(void* _641, uint64_t _642);
void* memset(void* _643, uint32_t _644, uint64_t _645);


/* Global Variable Definitions and Initialization */


/* LLVM Intrinsic Builtin Function Bodies */
static __forceinline double llvm_select_f64(llvm_cbe_bool condition, double iftrue, double ifnot) {
  double r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline llvm_cbe_bool llvm_select_llvm_cbe_bool(llvm_cbe_bool condition, llvm_cbe_bool iftrue, llvm_cbe_bool ifnot) {
  llvm_cbe_bool r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline uint64_t llvm_select_u64(llvm_cbe_bool condition, uint64_t iftrue, uint64_t ifnot) {
  uint64_t r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline uint64_t llvm_add_u64(uint64_t a, uint64_t b) {
  uint64_t r = a + b;
  return r;
}
static __forceinline uint64_t llvm_sub_u64(uint64_t a, uint64_t b) {
  uint64_t r = a - b;
  return r;
}
static __forceinline uint64_t llvm_mul_u64(uint64_t a, uint64_t b) {
  uint64_t r = a * b;
  return r;
}
static __forceinline uint64_t llvm_lshr_u64(uint64_t a, uint64_t b) {
  uint64_t r = a >> b;
  return r;
}
static __forceinline double llvm_OC_fabs_OC_f64(double a) {
  double r;
  r = fabs(a);
  return r;
}
static __forceinline double llvm_OC_fmuladd_OC_f64(double a, double b, double c) {
  double r;
  r = a * b + c;
  return r;
}
static __forceinline uint64_t llvm_OC_smin_OC_i64(int64_t a, int64_t b) {
  uint64_t r;
  r = a < b ? a : b;
  return r;
}
static __forceinline uint64_t llvm_OC_smax_OC_i64(int64_t a, int64_t b) {
  uint64_t r;
  r = a > b ? a : b;
  return r;
}
static __forceinline uint64_t llvm_OC_ctpop_OC_i64(uint64_t a) {
  uint64_t r;
  int i;
  r = 0;
  int bitwidth = 64;
  for (i = 0; i < bitwidth; i++)
    if ( (a >> i ) & 1 )
      r++;
  return r;
}
static __forceinline uint64_t llvm_OC_ctlz_OC_i64(uint64_t a, llvm_cbe_bool b) {
  uint64_t r;
  int i;
  r = 0;
  int bitwidth = 64;
  for (i = bitwidth - 1; i >= 0; i--)
    if ( ((a >> i ) & 1) == 0 )
      r++;
    else
      break;
  return r;
}


/* Function Bodies */
static const ConstantDoubleTy FPConstant1 = 0x7FF8000000000000ULL;    /* nan */

double rk_epinow2_density_raw(void* _1, uint64_t _2, void* _3, uint64_t _4) {
  double _5;
  uint64_t _6;
  double _7;
  uint64_t _8;
  double _9;
  uint64_t _10;
  double _11;
  uint64_t _12;
  double _13;
  uint64_t _14;
  double _15;
  uint64_t _16;
  double _17;
  uint64_t _18;
  double _19;
  double _20;
  double _21;
  void* _22;
  void* _23;
  void* _24;
  double _25;
  double _26;
  double _26__PHI_TEMPORARY;
  uint64_t _27;
  uint64_t _27__PHI_TEMPORARY;
  double _28;
  double _29;
  uint64_t _30;
  double _31;
  uint64_t _32;
  uint64_t _33;
  uint64_t _33__PHI_TEMPORARY;
  double _34;
  double _35;
  double _36;
  double _37;
  double _38;
  double _39;
  double _40;
  double _41;
  double _41__PHI_TEMPORARY;
  uint64_t _42;
  uint64_t _42__PHI_TEMPORARY;
  double _43;
  double _44;
  uint64_t _45;
  double _46;
  double _46__PHI_TEMPORARY;
  uint64_t _47;
  uint64_t _47__PHI_TEMPORARY;
  double _48;
  double _49;
  double _49__PHI_TEMPORARY;
  uint64_t _50;
  void* _51;
  double _52;
  double _53;
  double _54;
  uint64_t _55;
  double _56;
  uint64_t _57;
  uint64_t _57__PHI_TEMPORARY;
  double _58;
  double _58__PHI_TEMPORARY;
  double _59;
  double _59__PHI_TEMPORARY;
  double _60;
  double _61;
  double _62;
  double _63;
  double _64;
  double _65;
  uint64_t _66;
  double _67;
  double _68;
  double _69;
  uint64_t _70;
  uint64_t _70__PHI_TEMPORARY;
  void* _71;
  double _72;
  double _73;
  uint64_t _74;
  uint64_t _75;
  uint64_t _76;
  uint64_t _76__PHI_TEMPORARY;
  uint64_t _77;
  uint64_t _78;
  double _79;
  double _79__PHI_TEMPORARY;
  uint64_t _80;
  uint64_t _81;
  uint64_t _81__PHI_TEMPORARY;
  double _82;
  double _82__PHI_TEMPORARY;
  double _83;
  double _84;
  double _85;
  uint64_t _86;
  uint64_t _87;
  uint64_t _87__PHI_TEMPORARY;
  double _88;
  double _88__PHI_TEMPORARY;
  double _89;
  double _90;
  uint64_t _91;
  double _92;
  double _92__PHI_TEMPORARY;
  double _93;
  double _94;
  double _95;
  double _95__PHI_TEMPORARY;
  double _96;
  double _97;
  double _98;
  double _99;
  double _100;
  double _101;
  double _102;
  void* _103;
  void* _104;
  double _105;
  double _105__PHI_TEMPORARY;
  uint64_t _106;
  uint64_t _106__PHI_TEMPORARY;
  double _107;
  double _107__PHI_TEMPORARY;
  double _108;
  double _109;
  double _110;
  double _111;
  double _112;
  double _113;
  double _114;
  double _115;
  double _116;
  double _116__PHI_TEMPORARY;
  double _117;
  double _118;
  uint64_t _119;
  double _120;
  double _120__PHI_TEMPORARY;

  if (((_2 != UINT64_C(2)) | (((int64_t)_4) < ((int64_t)UINT64_C(12))))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _122;
  }

_122:
  _5 = *(double*)_3;
  _6 = ((int64_t)_5);
  _7 = *(double*)(((&((uint8_t*)_3)[((int64_t)8)])));
  _8 = ((int64_t)_7);
  _9 = *(double*)(((&((uint8_t*)_3)[((int64_t)16)])));
  _10 = ((int64_t)_9);
  _11 = *(double*)(((&((uint8_t*)_3)[((int64_t)24)])));
  _12 = ((int64_t)_11);
  _13 = *(double*)(((&((uint8_t*)_3)[((int64_t)32)])));
  _14 = ((int64_t)_13);
  _15 = *(double*)(((&((uint8_t*)_3)[((int64_t)40)])));
  _16 = ((int64_t)_15);
  _17 = *(double*)(((&((uint8_t*)_3)[((int64_t)48)])));
  _18 = ((int64_t)_17);
  if ((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((((int64_t)_6) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_10) < ((int64_t)UINT64_C(1))))), 1, (((int64_t)_12) < ((int64_t)UINT64_C(2))))), 1, (((int64_t)_14) < ((int64_t)UINT64_C(0))))), 1, (((int64_t)_16) < ((int64_t)UINT64_C(1))))), 1, (((int64_t)_8) < ((int64_t)UINT64_C(0)))))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _123;
  }

_123:
  if ((llvm_select_llvm_cbe_bool((((uint64_t)_8) > ((uint64_t)_6)), 1, (((int64_t)_18) < ((int64_t)UINT64_C(1)))))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _124;
  }

_124:
  if ((_4 == (llvm_add_u64((llvm_add_u64(_12, 12)), (_14 << 1))))) {
    goto _125;
  } else {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  }

_125:
  _19 = *(double*)(((&((uint8_t*)_3)[((int64_t)56)])));
  if ((llvm_fcmp_ugt(_19, 0))) {
    goto _126;
  } else {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  }

_126:
  _20 = *(double*)(((&((uint8_t*)_3)[((int64_t)72)])));
  if ((llvm_fcmp_ugt(_20, 0))) {
    goto _127;
  } else {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  }

_127:
  _21 = *(double*)(((&((uint8_t*)_3)[((int64_t)80)])));
  if ((llvm_fcmp_ugt(_21, 0))) {
    goto _128;
  } else {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  }

_128:
  _22 = ((&((uint8_t*)_3)[((int64_t)96)]));
  _23 = ((&((double*)_22)[((int64_t)_12)]));
  _24 = ((&((double*)_23)[((int64_t)_14)]));
  _25 = *(double*)_22;
  if ((llvm_fcmp_une(_25, 0))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    _26__PHI_TEMPORARY = 0;   /* for PHI node */
    _27__PHI_TEMPORARY = 1;   /* for PHI node */
    goto _129;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_129:
  _26 = _26__PHI_TEMPORARY;
  _27 = _27__PHI_TEMPORARY;
  _28 = *(double*)(((&((double*)_22)[((int64_t)_27)])));
  if ((llvm_fcmp_olt(_28, 0))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _130;
  }

_130:
  _29 = _26 + _28;
  _30 = llvm_add_u64(_27, 1);
  if ((_30 == _12)) {
    goto _131;
  } else {
    _26__PHI_TEMPORARY = _29;   /* for PHI node */
    _27__PHI_TEMPORARY = _30;   /* for PHI node */
    goto _129;
  }

  } while (1); /* end of syntactic loop '' */
_131:
  if ((llvm_fcmp_ugt(_29, 0))) {
    goto _132;
  } else {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  }

_132:
  if ((((int64_t)_14) > ((int64_t)UINT64_C(0)))) {
    goto _133;
  } else {
    goto _134;
  }

_133:
  _31 = ((double)(int64_t)_8);
  _33__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _135;

  do {     /* Syntactic loop '' to make GCC happy */
_135:
  _33 = _33__PHI_TEMPORARY;
  _34 = *(double*)(((&((double*)_23)[((int64_t)_33)])));
  if ((llvm_fcmp_olt(_34, 0))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _136;
  }

_136:
  _35 = *(double*)(((&((double*)_24)[((int64_t)_33)])));
  if ((llvm_select_llvm_cbe_bool((llvm_fcmp_olt(_35, 1)), 1, (llvm_fcmp_ogt(_35, _31))))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _137;
  }

_137:
  _32 = llvm_add_u64(_33, 1);
  if ((_32 == _14)) {
    goto _134;
  } else {
    _33__PHI_TEMPORARY = _32;   /* for PHI node */
    goto _135;
  }

  } while (1); /* end of syntactic loop '' */
_134:
  _36 = *(double*)_1;
  _37 =  /*tail*/ exp(_36);
  _41__PHI_TEMPORARY = 0;   /* for PHI node */
  _42__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _138;

_139:
  _38 =  /*tail*/ fmax(((_37 + -1) / (_37 * _44)), -1);
  _39 =  /*tail*/ llvm_OC_fabs_OC_f64((_19 + 1));
  if (((((int64_t)_18) > ((int64_t)UINT64_C(0))) & (llvm_fcmp_ogt(_39, _19)))) {
    goto _140;
  } else {
    _49__PHI_TEMPORARY = _38;   /* for PHI node */
    goto _141;
  }

_140:
  _40 = -(_37);
  _46__PHI_TEMPORARY = _38;   /* for PHI node */
  _47__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _142;

  do {     /* Syntactic loop '' to make GCC happy */
_138:
  _41 = _41__PHI_TEMPORARY;
  _42 = _42__PHI_TEMPORARY;
  _43 = *(double*)(((&((double*)_22)[((int64_t)_42)])));
  _44 = _41 + ((_43 * (((double)(uint64_t)_42))) / _29);
  _45 = llvm_add_u64(_42, 1);
  if ((_45 == _12)) {
    goto _139;
  } else {
    _41__PHI_TEMPORARY = _44;   /* for PHI node */
    _42__PHI_TEMPORARY = _45;   /* for PHI node */
    goto _138;
  }

  } while (1); /* end of syntactic loop '' */
  do {     /* Syntactic loop '' to make GCC happy */
_142:
  _46 = _46__PHI_TEMPORARY;
  _47 = _47__PHI_TEMPORARY;
  _48 = -(_46);
  _57__PHI_TEMPORARY = 1;   /* for PHI node */
  _58__PHI_TEMPORARY = 0;   /* for PHI node */
  _59__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _143;

  do {     /* Syntactic loop '' to make GCC happy */
_143:
  _57 = _57__PHI_TEMPORARY;
  _58 = _58__PHI_TEMPORARY;
  _59 = _59__PHI_TEMPORARY;
  _60 = *(double*)(((&((double*)_22)[((int64_t)_57)])));
  _61 = ((double)(uint64_t)_57);
  _62 =  /*tail*/ exp((_48 * _61));
  _63 = (_60 / _29) * _62;
  _64 = _59 + _63;
  _65 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_63, _61, _58);
  _66 = llvm_add_u64(_57, 1);
  if ((_66 == _12)) {
    goto _144;
  } else {
    _57__PHI_TEMPORARY = _66;   /* for PHI node */
    _58__PHI_TEMPORARY = _65;   /* for PHI node */
    _59__PHI_TEMPORARY = _64;   /* for PHI node */
    goto _143;
  }

  } while (1); /* end of syntactic loop '' */
_144:
  _52 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_37, _64, -1);
  _53 = _52 / (_65 * _40);
  _54 = _46 - _53;
  _55 = llvm_add_u64(_47, 1);
  _56 =  /*tail*/ llvm_OC_fabs_OC_f64(_53);
  if ((llvm_select_llvm_cbe_bool((((int64_t)_55) < ((int64_t)_18)), (llvm_fcmp_ogt(_56, _19)), 0))) {
    _46__PHI_TEMPORARY = _54;   /* for PHI node */
    _47__PHI_TEMPORARY = _55;   /* for PHI node */
    goto _142;
  } else {
    _49__PHI_TEMPORARY = _54;   /* for PHI node */
    goto _141;
  }

  } while (1); /* end of syntactic loop '' */
_141:
  _49 = _49__PHI_TEMPORARY;
  _50 = llvm_add_u64(_10, _6);
  _51 =  /*tail*/ malloc((_50 << 3));
  if ((_51 == ((void*)/*NULL*/0))) {
    _120__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _121;
  } else {
    goto _145;
  }

_145:
  _67 = *(double*)(((&((uint8_t*)_1)[((int64_t)8)])));
  _68 =  /*tail*/ llvm_OC_fmuladd_OC_f64((-(_49)), (((double)(uint64_t)_10)), _67);
  _69 =  /*tail*/ exp(_68);
  *(double*)_51 = _69;
  if ((((int64_t)_10) > ((int64_t)UINT64_C(1)))) {
    _70__PHI_TEMPORARY = 1;   /* for PHI node */
    goto _146;
  } else {
    goto _147;
  }

_147:
  if ((((int64_t)_6) > ((int64_t)UINT64_C(0)))) {
    _76__PHI_TEMPORARY = _10;   /* for PHI node */
    goto _148;
  } else {
    goto _149;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_146:
  _70 = _70__PHI_TEMPORARY;
  _71 = ((&((double*)_51)[((int64_t)_70)]));
  _72 = *(double*)(((&((uint8_t*)_71)[((int64_t)-8)])));
  _73 =  /*tail*/ exp(_49);
  *(double*)_71 = (_72 * _73);
  _74 = llvm_add_u64(_70, 1);
  if ((_74 == _10)) {
    goto _147;
  } else {
    _70__PHI_TEMPORARY = _74;   /* for PHI node */
    goto _146;
  }

  } while (1); /* end of syntactic loop '' */
_149:
  _75 =  /*tail*/ llvm_OC_smin_OC_i64(_14, _16);
  if ((((int64_t)_75) > ((int64_t)UINT64_C(0)))) {
    _87__PHI_TEMPORARY = 0;   /* for PHI node */
    _88__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _150;
  } else {
    goto _151;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_148:
  _76 = _76__PHI_TEMPORARY;
  _77 =  /*tail*/ llvm_OC_smax_OC_i64((llvm_sub_u64(_76, _12)), -1);
  _78 = llvm_add_u64(_77, 1);
  if ((((int64_t)_78) < ((int64_t)_76))) {
    _81__PHI_TEMPORARY = _78;   /* for PHI node */
    _82__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _152;
  } else {
    _79__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _153;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_152:
  _81 = _81__PHI_TEMPORARY;
  _82 = _82__PHI_TEMPORARY;
  _83 = *(double*)(((&((double*)_51)[((int64_t)_81)])));
  _84 = *(double*)(((&((double*)_22)[((int64_t)(llvm_sub_u64(_76, _81)))])));
  _85 = _82 + ((_83 * _84) / _29);
  _86 = llvm_add_u64(_81, 1);
  if ((((int64_t)_86) < ((int64_t)_76))) {
    _81__PHI_TEMPORARY = _86;   /* for PHI node */
    _82__PHI_TEMPORARY = _85;   /* for PHI node */
    goto _152;
  } else {
    _79__PHI_TEMPORARY = _85;   /* for PHI node */
    goto _153;
  }

  } while (1); /* end of syntactic loop '' */
_153:
  _79 = _79__PHI_TEMPORARY;
  *(double*)(((&((double*)_51)[((int64_t)_76)]))) = (_37 * _79);
  _80 = llvm_add_u64(_76, 1);
  if ((((int64_t)_80) < ((int64_t)_50))) {
    _76__PHI_TEMPORARY = _80;   /* for PHI node */
    goto _148;
  } else {
    goto _149;
  }

  } while (1); /* end of syntactic loop '' */
_151:
  if ((_75 == UINT64_C(0))) {
    _95__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _154;
  } else {
    _92__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _155;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_150:
  _87 = _87__PHI_TEMPORARY;
  _88 = _88__PHI_TEMPORARY;
  _89 = *(double*)(((&((double*)_23)[((int64_t)_87)])));
  _90 = _88 + _89;
  _91 = llvm_add_u64(_87, 1);
  if ((_91 == _75)) {
    _92__PHI_TEMPORARY = _90;   /* for PHI node */
    goto _155;
  } else {
    _87__PHI_TEMPORARY = _91;   /* for PHI node */
    _88__PHI_TEMPORARY = _90;   /* for PHI node */
    goto _150;
  }

  } while (1); /* end of syntactic loop '' */
_155:
  _92 = _92__PHI_TEMPORARY;
  _93 =  /*tail*/ log((_92 / (((double)(int64_t)_75))));
  _94 =  /*tail*/ fmax(0, _93);
  _95__PHI_TEMPORARY = _94;   /* for PHI node */
  goto _154;

_154:
  _95 = _95__PHI_TEMPORARY;
  _96 = *(double*)(((&((uint8_t*)_3)[((int64_t)64)])));
  _97 = (_36 - _96) / _20;
  _98 = (_67 - _95) / _21;
  _99 = log(_20);
  _100 = log(_21);
  _101 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_97, _97, (_98 * _98));
  _102 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_101, -0.5, ((-1.8378770664093453 - _99) - _100));
  if ((((int64_t)_14) > ((int64_t)UINT64_C(0)))) {
    goto _156;
  } else {
    _105__PHI_TEMPORARY = _102;   /* for PHI node */
    goto _157;
  }

_156:
  _103 = ((&((uint8_t*)(((&((double*)_51)[((int64_t)_10)]))))[((int64_t)-8)]));
  _104 = ((&((uint8_t*)_3)[((int64_t)88)]));
  _106__PHI_TEMPORARY = 0;   /* for PHI node */
  _107__PHI_TEMPORARY = _102;   /* for PHI node */
  goto _158;

_157:
  _105 = _105__PHI_TEMPORARY;
   /*tail*/ free(_51);
  _120__PHI_TEMPORARY = _105;   /* for PHI node */
  goto _121;

  do {     /* Syntactic loop '' to make GCC happy */
_158:
  _106 = _106__PHI_TEMPORARY;
  _107 = _107__PHI_TEMPORARY;
  _108 = *(double*)(((&((double*)_24)[((int64_t)_106)])));
  _109 = *(double*)(((&((double*)_103)[((int64_t)(((int64_t)_108)))])));
  _110 = *(double*)(((&((double*)_23)[((int64_t)_106)])));
  if ((llvm_fcmp_oeq(_110, 0))) {
    goto _159;
  } else {
    goto _160;
  }

_160:
  _112 =  /*tail*/ log(_109);
  _113 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_110, _112, (-(_109)));
  _114 =  /*tail*/ lgamma((_110 + 1));
  _115 = _113 - _114;
  _116__PHI_TEMPORARY = _115;   /* for PHI node */
  goto _161;

_159:
  _111 = -(_109);
  _116__PHI_TEMPORARY = _111;   /* for PHI node */
  goto _161;

_161:
  _116 = _116__PHI_TEMPORARY;
  _117 = *(double*)_104;
  _118 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_117, _116, _107);
  _119 = llvm_add_u64(_106, 1);
  if ((_119 == _14)) {
    _105__PHI_TEMPORARY = _118;   /* for PHI node */
    goto _157;
  } else {
    _106__PHI_TEMPORARY = _119;   /* for PHI node */
    _107__PHI_TEMPORARY = _118;   /* for PHI node */
    goto _158;
  }

  } while (1); /* end of syntactic loop '' */
_121:
  _120 = _120__PHI_TEMPORARY;
  return _120;
}


void rk_epinow2_gradient_raw(void* _162, uint64_t _163, void* _164, uint64_t _165, void* _166) {
  void* _167;
  uint32_t _168;
  uint32_t _169;

  if ((((int64_t)_163) > ((int64_t)UINT64_C(0)))) {
    goto _170;
  } else {
    goto _171;
  }

_170:
  _167 = memset(_166, 0, (_163 << 3));
  goto _171;

_171:
  _168 = enzyme_dup;
  _169 = enzyme_const;
  differk_epinow2_density_raw(_162, _166, _163, _164, _165, 1);
}


static void differk_epinow2_density_raw(void* _172, void* llvm_cbe__27_, uint64_t _173, void* _174, uint64_t _175, double llvm_cbe_differeturn) {
  uint64_t llvm_cbe_iv15_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv19_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv21_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv23_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv25_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv27_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv29_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv13_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_iv17_27_ac;    /* Address-exposed local */
  uint64_t llvm_cbe_loopLimit_cache;    /* Address-exposed local */
  double llvm_cbe__27_de;    /* Address-exposed local */
  double llvm_cbe__27_de43;    /* Address-exposed local */
  double llvm_cbe__27_de44;    /* Address-exposed local */
  double llvm_cbe__27_de49;    /* Address-exposed local */
  double llvm_cbe__21_manual_lcssa_cache;    /* Address-exposed local */
  double llvm_cbe__27_de54;    /* Address-exposed local */
  double llvm_cbe__27_de55;    /* Address-exposed local */
  double llvm_cbe__27_de56;    /* Address-exposed local */
  double llvm_cbe__27_de61;    /* Address-exposed local */
  double llvm_cbe__27_de62;    /* Address-exposed local */
  double llvm_cbe__27_de63;    /* Address-exposed local */
  double llvm_cbe__27_de64;    /* Address-exposed local */
  void* llvm_cbe__27_mi_cache;    /* Address-exposed local */
  double llvm_cbe__27_de66;    /* Address-exposed local */
  double llvm_cbe__cache;    /* Address-exposed local */
  double llvm_cbe__27_de74;    /* Address-exposed local */
  double llvm_cbe__27_de75;    /* Address-exposed local */
  double llvm_cbe__27_de76;    /* Address-exposed local */
  double llvm_cbe__27_de77;    /* Address-exposed local */
  void* llvm_cbe__cache78;    /* Address-exposed local */
  double llvm_cbe__27_de89;    /* Address-exposed local */
  void* llvm_cbe__21_manual_lcssa90_cache;    /* Address-exposed local */
  double llvm_cbe__27_de94;    /* Address-exposed local */
  void* llvm_cbe__21_manual_lcssa95_cache;    /* Address-exposed local */
  double llvm_cbe__27_de97;    /* Address-exposed local */
  double llvm_cbe__27_de98;    /* Address-exposed local */
  double llvm_cbe__27_de99;    /* Address-exposed local */
  double llvm_cbe__27_de105;    /* Address-exposed local */
  double llvm_cbe__27_de106;    /* Address-exposed local */
  double llvm_cbe__27_de107;    /* Address-exposed local */
  void* llvm_cbe__21_manual_lcssa111_cache;    /* Address-exposed local */
  double llvm_cbe__27_de118;    /* Address-exposed local */
  void* llvm_cbe__cache119;    /* Address-exposed local */
  double llvm_cbe__27_de123;    /* Address-exposed local */
  double llvm_cbe__27_de133;    /* Address-exposed local */
  double llvm_cbe__27_de134;    /* Address-exposed local */
  double llvm_cbe__27_de138;    /* Address-exposed local */
  double llvm_cbe__27_de168;    /* Address-exposed local */
  void* llvm_cbe__cache169;    /* Address-exposed local */
  double llvm_cbe__27_de183;    /* Address-exposed local */
  double llvm_cbe__27_de184;    /* Address-exposed local */
  double llvm_cbe__27_de191;    /* Address-exposed local */
  double llvm_cbe__27_de192;    /* Address-exposed local */
  void* llvm_cbe__21_manual_lcssa193_cache;    /* Address-exposed local */
  double llvm_cbe__27_de227;    /* Address-exposed local */
  double llvm_cbe__27_de243;    /* Address-exposed local */
  double llvm_cbe__27_de259;    /* Address-exposed local */
  double llvm_cbe__27_de260;    /* Address-exposed local */
  double llvm_cbe__27_de269;    /* Address-exposed local */
  double llvm_cbe__27_de270;    /* Address-exposed local */
  double llvm_cbe__cache272;    /* Address-exposed local */
  double llvm_cbe__27_de273;    /* Address-exposed local */
  double llvm_cbe__27_de280;    /* Address-exposed local */
  double llvm_cbe__27_de281;    /* Address-exposed local */
  llvm_cbe_bool llvm_cbe__cache282;    /* Address-exposed local */
  double llvm_cbe__27_de288;    /* Address-exposed local */
  double llvm_cbe__27_de289;    /* Address-exposed local */
  double llvm_cbe__27_de295;    /* Address-exposed local */
  double llvm_cbe__27_de315;    /* Address-exposed local */
  double llvm_cbe__27_de318;    /* Address-exposed local */
  double llvm_cbe__27_de320;    /* Address-exposed local */
  double llvm_cbe__27_de321;    /* Address-exposed local */
  double llvm_cbe__27_de332;    /* Address-exposed local */
  double llvm_cbe__27_de333;    /* Address-exposed local */
  double llvm_cbe__27_de353;    /* Address-exposed local */
  uint64_t llvm_cbe_loopLimit_cache373;    /* Address-exposed local */
  llvm_cbe_bool llvm_cbe__cache378;    /* Address-exposed local */
  uint8_t llvm_cbe__cache379;    /* Address-exposed local */
  double _176;
  uint64_t _177;
  double _178;
  uint64_t _179;
  double _180;
  uint64_t _181;
  double _182;
  uint64_t _183;
  double _184;
  uint64_t _185;
  double _186;
  uint64_t _187;
  double _188;
  uint64_t _189;
  double _190;
  double _191;
  double _192;
  void* _193;
  void* _194;
  void* _195;
  double _196;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  double _197;
  double _197__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  double _198;
  double _199;
  double _200;
  uint64_t llvm_cbe_iv13;
  uint64_t llvm_cbe_iv13__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next14;
  void* _201;
  double _202;
  double _203;
  uint64_t _204;
  uint64_t _204__PHI_TEMPORARY;
  double _205;
  double _206;
  uint64_t _207;
  double llvm_cbe__21_manual_lcssa;
  double llvm_cbe__21_manual_lcssa__PHI_TEMPORARY;
  double _208;
  double _209;
  double _210;
  uint64_t _211;
  uint64_t _212;
  uint64_t llvm_cbe_iv15;
  uint64_t llvm_cbe_iv15__PHI_TEMPORARY;
  double _213;
  double _213__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next16;
  double _214;
  double _215;
  uint64_t llvm_cbe_iv17;
  uint64_t llvm_cbe_iv17__PHI_TEMPORARY;
  double _216;
  double _216__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next18;
  void* _217;
  uint64_t _218;
  uint64_t _219;
  uint64_t _220;
  uint64_t _221;
  void* _222;
  void* _223;
  void* _223__PHI_TEMPORARY;
  void* _224;
  void* _225;
  uint64_t _226;
  uint64_t _227;
  uint64_t _228;
  uint64_t _229;
  uint64_t _230;
  void* _231;
  void* _232;
  void* _232__PHI_TEMPORARY;
  void* _233;
  uint64_t _234;
  uint64_t _235;
  uint64_t _236;
  uint64_t _237;
  void* _238;
  void* _239;
  void* _239__PHI_TEMPORARY;
  void* _240;
  uint64_t _241;
  uint64_t _242;
  uint64_t _243;
  uint64_t _244;
  void* _245;
  void* _246;
  void* _246__PHI_TEMPORARY;
  double _247;
  uint64_t _248;
  uint64_t _248__PHI_TEMPORARY;
  double _249;
  double _249__PHI_TEMPORARY;
  uint64_t _250;
  uint64_t _251;
  void* llvm_cbe__27_mi;
  void* _252;
  void* _253;
  void* llvm_cbe__27_ipg;
  double _254;
  double _255;
  double _256;
  uint64_t _257;
  double llvm_cbe__21_manual_lcssa95;
  double llvm_cbe__21_manual_lcssa95__PHI_TEMPORARY;
  double llvm_cbe__21_manual_lcssa90;
  double llvm_cbe__21_manual_lcssa90__PHI_TEMPORARY;
  void* _258;
  void* _259;
  double _260;
  double _261;
  double _262;
  double _263;
  double llvm_cbe__21_manual_lcssa111;
  double llvm_cbe__21_manual_lcssa111__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv19;
  uint64_t llvm_cbe_iv19__PHI_TEMPORARY;
  double _264;
  double _264__PHI_TEMPORARY;
  double _265;
  double _265__PHI_TEMPORARY;
  void* _266;
  uint64_t _267;
  uint64_t llvm_cbe_iv_2e_next20;
  double _268;
  double _269;
  double _270;
  double _271;
  double _272;
  double _273;
  uint64_t _274;
  uint64_t llvm_cbe_smax41;
  uint64_t _275;
  uint64_t _276;
  void* llvm_cbe__malloccache;
  void* llvm_cbe__21_manual_lcssa193_malloccache;
  uint64_t llvm_cbe_iv21;
  uint64_t llvm_cbe_iv21__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next22;
  void* _277;
  void* llvm_cbe__27_ipg139;
  double _278;
  double _279;
  uint64_t _280;
  uint64_t _281;
  uint64_t llvm_cbe_iv23;
  uint64_t llvm_cbe_iv23__PHI_TEMPORARY;
  uint64_t llvm_cbe_smax42;
  uint64_t _282;
  uint64_t llvm_cbe_smax;
  uint64_t _283;
  uint64_t _284;
  uint64_t _285;
  void* _286;
  void* llvm_cbe__21_manual_lcssa193_malloccache199;
  double _287;
  double _287__PHI_TEMPORARY;
  void* llvm_cbe__27_ipg163;
  void* _288;
  double llvm_cbe__21_manual_lcssa193;
  double llvm_cbe__21_manual_lcssa193__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv25;
  uint64_t llvm_cbe_iv25__PHI_TEMPORARY;
  double _289;
  double _289__PHI_TEMPORARY;
  void* _290;
  void* _291;
  uint64_t _292;
  void* llvm_cbe__27_ipg244;
  double _293;
  double _294;
  double _295;
  uint64_t llvm_cbe_iv27;
  uint64_t llvm_cbe_iv27__PHI_TEMPORARY;
  double _296;
  double _296__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next28;
  double _297;
  double _298;
  double _299;
  double _299__PHI_TEMPORARY;
  double _300;
  double _301;
  double _302;
  double _302__PHI_TEMPORARY;
  double _303;
  double _304;
  void* llvm_cbe__27_ipg297;
  void* _305;
  void* _306;
  uint64_t _307;
  uint64_t llvm_cbe_iv29;
  uint64_t llvm_cbe_iv29__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next30;
  double _308;
  uint64_t _309;
  void* llvm_cbe__27_ipg298;
  double _310;
  double _311;
  double _312;
  uint64_t _313;
  uint64_t _313__PHI_TEMPORARY;
  void* llvm_cbe__21_manual_lcssa367;
  void* llvm_cbe__21_manual_lcssa367__PHI_TEMPORARY;
  double llvm_cbe__21_manual_lcssa366;
  double llvm_cbe__21_manual_lcssa366__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__21_manual_lcssa365;
  llvm_cbe_bool llvm_cbe__21_manual_lcssa365__PHI_TEMPORARY;
  uint64_t _314;
  llvm_cbe_bool _315;
  uint64_t _316;
  uint64_t _317;
  llvm_cbe_bool _318;
  uint64_t _319;
  double _320;
  double llvm_cbe__unwrap;
  double _321;
  double _322;
  double _323;
  double _324;
  double llvm_cbe__unwrap46;
  double _325;
  double llvm_cbe__unwrap50;
  double _326;
  double llvm_cbe__unwrap51;
  double _327;
  double llvm_cbe__unwrap52;
  double _328;
  double _329;
  double _330;
  double _331;
  double _332;
  double _333;
  double _334;
  double _335;
  double _336;
  double llvm_cbe__unwrap58;
  uint64_t llvm_cbe__unwrap60;
  double _337;
  double _338;
  uint64_t _339;
  void* llvm_cbe_forfree;
  uint64_t _340;
  void* llvm_cbe_forfree96;
  uint64_t _341;
  uint64_t _342;
  void* llvm_cbe_forfree112;
  uint64_t _343;
  void* llvm_cbe_forfree120;
  uint64_t _344;
  llvm_cbe_bool _345;
  uint64_t _346;
  double _347;
  double _348;
  double _349;
  uint64_t _350;
  double _351;
  double _352;
  double _353;
  double _354;
  uint64_t _355;
  uint64_t _356;
  void* _357;
  double _358;
  double _359;
  double _360;
  double _361;
  double llvm_cbe__unwrap69;
  double llvm_cbe__unwrap71;
  double llvm_cbe__unwrap73;
  double _362;
  double _363;
  double _364;
  double _365;
  double _366;
  double _367;
  double _368;
  double _369;
  double _370;
  void* llvm_cbe__27_ipg_unwrap;
  double _371;
  void* _372;
  double _373;
  double llvm_cbe__unwrap81;
  double llvm_cbe__unwrap85;
  double _374;
  llvm_cbe_bool llvm_cbe__unwrap88;
  double _375;
  double _376;
  double _377;
  double _378;
  double _379;
  double _380;
  double _381;
  double _382;
  uint64_t _383;
  void* _384;
  double _385;
  double llvm_cbe__unwrap91;
  double _386;
  double llvm_cbe__unwrap92;
  double llvm_cbe__unwrap93;
  double _387;
  uint64_t _388;
  void* _389;
  double _390;
  double _391;
  double _392;
  double _393;
  double _394;
  uint64_t _395;
  double _396;
  double _397;
  uint64_t _398;
  double _399;
  double _400;
  uint64_t _401;
  double llvm_cbe__unwrap101;
  uint64_t llvm_cbe__unwrap103;
  double _402;
  uint64_t _403;
  uint64_t _404;
  uint64_t llvm_cbe_iv_2e_next20_unwrap;
  double llvm_cbe__unwrap104;
  double _405;
  double _406;
  double _407;
  double _408;
  double _409;
  double _410;
  uint64_t _411;
  uint64_t _412;
  double llvm_cbe__unwrap110;
  double llvm_cbe__unwrap114;
  uint64_t _413;
  uint64_t _414;
  void* _415;
  uint64_t _416;
  double _417;
  double _418;
  double _419;
  uint64_t _420;
  uint64_t _421;
  void* _422;
  double _423;
  double _424;
  double _425;
  double _426;
  double _427;
  double _428;
  double _429;
  uint64_t _430;
  llvm_cbe_bool _431;
  double _432;
  double _433;
  double _434;
  double _435;
  uint64_t _436;
  double llvm_cbe__unwrap125;
  uint64_t llvm_cbe__unwrap127;
  double llvm_cbe__unwrap129;
  uint64_t _437;
  void* llvm_cbe_forfree170;
  uint64_t _438;
  void* llvm_cbe_forfree197;
  uint64_t _439;
  void* _440;
  uint64_t llvm_cbe_iv_2e_next22_unwrap;
  void* llvm_cbe__27_ipg132_unwrap;
  double _441;
  double _442;
  double _443;
  uint64_t _444;
  double _445;
  double _446;
  double _447;
  uint64_t _448;
  void* _449;
  double llvm_cbe__unwrap137;
  double _450;
  double _451;
  double _452;
  double _453;
  double _454;
  uint64_t _455;
  void* llvm_cbe__27_ipg139_unwrap;
  double _456;
  uint64_t _457;
  llvm_cbe_bool _458;
  uint64_t _459;
  double llvm_cbe__unwrap141;
  uint64_t llvm_cbe__unwrap142;
  double llvm_cbe__unwrap143;
  uint64_t _460;
  uint64_t llvm_cbe__unwrap148;
  double llvm_cbe__unwrap149;
  uint64_t _461;
  llvm_cbe_bool _462;
  uint64_t _463;
  uint64_t _464;
  uint64_t _465;
  void* llvm_cbe__unwrap200;
  void* llvm_cbe_forfree202;
  uint64_t _466;
  double llvm_cbe__unwrap153;
  uint64_t llvm_cbe__unwrap154;
  double llvm_cbe__unwrap158;
  uint64_t _467;
  uint64_t llvm_cbe__unwrap162;
  uint64_t _468;
  void* _469;
  double llvm_cbe__unwrap165;
  uint64_t llvm_cbe__unwrap167;
  void* llvm_cbe__27_ipg163_unwrap;
  double _470;
  double _471;
  double _472;
  uint64_t _473;
  double llvm_cbe__unwrap173;
  uint64_t llvm_cbe__unwrap174;
  double llvm_cbe__unwrap175;
  uint64_t _474;
  uint64_t _475;
  void* _476;
  double _477;
  double _478;
  uint64_t _479;
  double llvm_cbe__unwrap182;
  double _480;
  double _481;
  double _482;
  uint64_t _483;
  double llvm_cbe__unwrap186;
  uint64_t _484;
  double _485;
  double _486;
  double _487;
  double _488;
  double _489;
  double _490;
  uint64_t _491;
  uint64_t _492;
  double llvm_cbe__unwrap206;
  uint64_t llvm_cbe__unwrap207;
  double llvm_cbe__unwrap208;
  uint64_t _493;
  uint64_t _494;
  uint64_t _495;
  double llvm_cbe__unwrap215;
  uint64_t llvm_cbe__unwrap216;
  double llvm_cbe__unwrap220;
  uint64_t _496;
  uint64_t _497;
  void* _498;
  void* _499;
  double _500;
  double _501;
  double _502;
  uint64_t _503;
  uint64_t _504;
  double llvm_cbe__unwrap230;
  uint64_t llvm_cbe__unwrap231;
  double llvm_cbe__unwrap234;
  uint64_t _505;
  uint64_t llvm_cbe__unwrap239;
  double llvm_cbe__unwrap242;
  double _506;
  double _507;
  uint64_t _508;
  uint64_t _509;
  void* _510;
  void* llvm_cbe__27_ipg244_unwrap;
  double _511;
  double _512;
  uint64_t _513;
  double _514;
  double _515;
  uint64_t _516;
  uint64_t _517;
  llvm_cbe_bool _518;
  uint64_t _519;
  double llvm_cbe__unwrap246;
  double llvm_cbe__unwrap249;
  uint64_t _520;
  uint64_t llvm_cbe__unwrap251;
  double llvm_cbe__unwrap253;
  double llvm_cbe__unwrap256;
  uint64_t _521;
  double _522;
  double _523;
  double _524;
  double llvm_cbe__unwrap262;
  double llvm_cbe__unwrap264;
  double llvm_cbe__unwrap267;
  double llvm_cbe__unwrap268;
  double _525;
  double _526;
  double _527;
  double _528;
  double _529;
  double _530;
  double _531;
  double _532;
  double llvm_cbe__unwrap279;
  double _533;
  double _534;
  double _535;
  double _536;
  double _537;
  double _538;
  double _539;
  llvm_cbe_bool _540;
  double llvm_cbe__unwrap284;
  uint64_t llvm_cbe__unwrap286;
  double _541;
  double llvm_cbe__unwrap292;
  double _542;
  double _543;
  double _544;
  double _545;
  double _546;
  uint64_t _547;
  void* _548;
  double llvm_cbe__unwrap300;
  double llvm_cbe__unwrap304;
  double llvm_cbe__unwrap308;
  double llvm_cbe__unwrap312;
  void* llvm_cbe__27_ipg298_unwrap;
  double _549;
  double _550;
  uint64_t _551;
  double _552;
  double _553;
  double _554;
  double _555;
  uint64_t _556;
  double _557;
  double _558;
  double _559;
  double _560;
  double _561;
  uint64_t _562;
  double llvm_cbe__unwrap327;
  void* llvm_cbe__unwrap329;
  double llvm_cbe__unwrap331;
  double _563;
  double _564;
  double _565;
  double _566;
  double _567;
  uint64_t _568;
  void* _569;
  double llvm_cbe__unwrap337;
  double llvm_cbe__unwrap342;
  double llvm_cbe__unwrap346;
  double llvm_cbe__unwrap349;
  double _570;
  double _571;
  uint64_t _572;
  double llvm_cbe__unwrap352;
  double _573;
  double _574;
  double _575;
  uint64_t _576;
  double llvm_cbe__unwrap358;
  double llvm_cbe__unwrap362;
  double _577;
  double _578;
  double _579;
  double _580;
  double llvm_cbe__unwrap370;
  uint64_t _581;
  double llvm_cbe__unwrap375;
  double _582;
  llvm_cbe_bool _583;
  double _584;
  double _585;
  uint8_t _586;

  llvm_cbe__27_de = 0;
  llvm_cbe__27_de43 = 0;
  llvm_cbe__27_de44 = 0;
  llvm_cbe__27_de49 = 0;
  llvm_cbe__27_de54 = 0;
  llvm_cbe__27_de55 = 0;
  llvm_cbe__27_de56 = 0;
  llvm_cbe__27_de61 = 0;
  llvm_cbe__27_de62 = 0;
  llvm_cbe__27_de63 = 0;
  llvm_cbe__27_de64 = 0;
  llvm_cbe__27_de66 = 0;
  llvm_cbe__27_de74 = 0;
  llvm_cbe__27_de75 = 0;
  llvm_cbe__27_de76 = 0;
  llvm_cbe__27_de77 = 0;
  llvm_cbe__27_de89 = 0;
  llvm_cbe__27_de94 = 0;
  llvm_cbe__27_de97 = 0;
  llvm_cbe__27_de98 = 0;
  llvm_cbe__27_de99 = 0;
  llvm_cbe__27_de105 = 0;
  llvm_cbe__27_de106 = 0;
  llvm_cbe__27_de107 = 0;
  llvm_cbe__27_de118 = 0;
  llvm_cbe__27_de123 = 0;
  llvm_cbe__27_de133 = 0;
  llvm_cbe__27_de134 = 0;
  llvm_cbe__27_de138 = 0;
  llvm_cbe__27_de168 = 0;
  llvm_cbe__27_de183 = 0;
  llvm_cbe__27_de184 = 0;
  llvm_cbe__27_de191 = 0;
  llvm_cbe__27_de192 = 0;
  llvm_cbe__27_de227 = 0;
  llvm_cbe__27_de243 = 0;
  llvm_cbe__27_de259 = 0;
  llvm_cbe__27_de260 = 0;
  llvm_cbe__27_de269 = 0;
  llvm_cbe__27_de270 = 0;
  llvm_cbe__27_de273 = 0;
  llvm_cbe__27_de280 = 0;
  llvm_cbe__27_de281 = 0;
  llvm_cbe__27_de288 = 0;
  llvm_cbe__27_de289 = 0;
  llvm_cbe__27_de295 = 0;
  llvm_cbe__27_de315 = 0;
  llvm_cbe__27_de318 = 0;
  llvm_cbe__27_de320 = 0;
  llvm_cbe__27_de321 = 0;
  llvm_cbe__27_de332 = 0;
  llvm_cbe__27_de333 = 0;
  llvm_cbe__27_de353 = 0;
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 8;
  if (((_173 != UINT64_C(2)) | (((int64_t)_175) < ((int64_t)UINT64_C(12))))) {
    goto _587;
  } else {
    goto _588;
  }

_588:
  _176 = *(double*)_174;
  _177 = ((int64_t)_176);
  _178 = *(double*)(((&((uint8_t*)_174)[((int64_t)8)])));
  _179 = ((int64_t)_178);
  _180 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  _181 = ((int64_t)_180);
  _182 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _183 = ((int64_t)_182);
  _184 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  _185 = ((int64_t)_184);
  _186 = *(double*)(((&((uint8_t*)_174)[((int64_t)40)])));
  _187 = ((int64_t)_186);
  _188 = *(double*)(((&((uint8_t*)_174)[((int64_t)48)])));
  _189 = ((int64_t)_188);
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 9;
  if ((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((((int64_t)_177) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_181) < ((int64_t)UINT64_C(1))))), 1, (((int64_t)_183) < ((int64_t)UINT64_C(2))))), 1, (((int64_t)_185) < ((int64_t)UINT64_C(0))))), 1, (((int64_t)_187) < ((int64_t)UINT64_C(1))))), 1, (((int64_t)_179) < ((int64_t)UINT64_C(0)))))) {
    goto _587;
  } else {
    goto _589;
  }

_589:
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 10;
  if ((llvm_select_llvm_cbe_bool((((uint64_t)_179) > ((uint64_t)_177)), 1, (((int64_t)_189) < ((int64_t)UINT64_C(1)))))) {
    goto _587;
  } else {
    goto _590;
  }

_590:
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 11;
  if ((_175 == (llvm_add_u64((llvm_add_u64(_183, 12)), (_185 << 1))))) {
    goto _591;
  } else {
    goto _587;
  }

_591:
  _190 = *(double*)(((&((uint8_t*)_174)[((int64_t)56)])));
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 0;
  if ((llvm_fcmp_ugt(_190, 0))) {
    goto _592;
  } else {
    goto _587;
  }

_592:
  _191 = *(double*)(((&((uint8_t*)_174)[((int64_t)72)])));
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 1;
  if ((llvm_fcmp_ugt(_191, 0))) {
    goto _593;
  } else {
    goto _587;
  }

_593:
  _192 = *(double*)(((&((uint8_t*)_174)[((int64_t)80)])));
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 2;
  if ((llvm_fcmp_ugt(_192, 0))) {
    goto _594;
  } else {
    goto _587;
  }

_594:
  _193 = ((&((uint8_t*)_174)[((int64_t)96)]));
  _194 = ((&((double*)_193)[((int64_t)_183)]));
  _195 = ((&((double*)_194)[((int64_t)_185)]));
  _196 = *(double*)_193;
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 3;
  if ((llvm_fcmp_une(_196, 0))) {
    goto _587;
  } else {
    goto llvm_cbe__2e_preheader11;
  }

llvm_cbe__2e_preheader11:
  llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
  _197__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _595;

  do {     /* Syntactic loop '' to make GCC happy */
_595:
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  _197 = _197__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _198 = *(double*)(((&((double*)_193)[((int64_t)llvm_cbe_iv_2e_next)])));
  if ((llvm_fcmp_olt(_198, 0))) {
    goto llvm_cbe__2e_loopexit12;
  } else {
    goto _596;
  }

_596:
  _199 = _197 + _198;
  if (((llvm_add_u64(llvm_cbe_iv_2e_next, 1)) == _183)) {
    goto _597;
  } else {
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    _197__PHI_TEMPORARY = _199;   /* for PHI node */
    goto _595;
  }

  } while (1); /* end of syntactic loop '' */
_597:
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 4;
  if ((llvm_fcmp_ugt(_199, 0))) {
    goto _598;
  } else {
    goto _587;
  }

_598:
  if ((((int64_t)_185) > ((int64_t)UINT64_C(0)))) {
    goto _599;
  } else {
    goto _600;
  }

_599:
  _200 = ((double)(int64_t)_179);
  llvm_cbe_iv13__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _601;

  do {     /* Syntactic loop '' to make GCC happy */
_601:
  llvm_cbe_iv13 = llvm_cbe_iv13__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next14 = llvm_add_u64(llvm_cbe_iv13, 1);
  _201 = ((&((double*)_194)[((int64_t)llvm_cbe_iv13)]));
  _202 = *(double*)_201;
  if ((llvm_fcmp_olt(_202, 0))) {
    _313__PHI_TEMPORARY = llvm_cbe_iv13;   /* for PHI node */
    llvm_cbe__21_manual_lcssa367__PHI_TEMPORARY = _201;   /* for PHI node */
    llvm_cbe__21_manual_lcssa366__PHI_TEMPORARY = _202;   /* for PHI node */
    llvm_cbe__21_manual_lcssa365__PHI_TEMPORARY = (llvm_fcmp_olt(_202, 0));   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  } else {
    goto _602;
  }

_602:
  _203 = *(double*)(((&((double*)_195)[((int64_t)llvm_cbe_iv13)])));
  if ((llvm_select_llvm_cbe_bool((llvm_fcmp_olt(_203, 1)), 1, (llvm_fcmp_ogt(_203, _200))))) {
    _313__PHI_TEMPORARY = llvm_cbe_iv13;   /* for PHI node */
    llvm_cbe__21_manual_lcssa367__PHI_TEMPORARY = _201;   /* for PHI node */
    llvm_cbe__21_manual_lcssa366__PHI_TEMPORARY = _202;   /* for PHI node */
    llvm_cbe__21_manual_lcssa365__PHI_TEMPORARY = (llvm_fcmp_olt(_202, 0));   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  } else {
    goto _603;
  }

_603:
  if ((llvm_cbe_iv_2e_next14 == _185)) {
    _204__PHI_TEMPORARY = llvm_cbe_iv13;   /* for PHI node */
    goto llvm_cbe__2e_loopexit10;
  } else {
    llvm_cbe_iv13__PHI_TEMPORARY = llvm_cbe_iv_2e_next14;   /* for PHI node */
    goto _601;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit10:
  _204 = _204__PHI_TEMPORARY;
  llvm_cbe_loopLimit_cache373 = _204;
  goto _600;

_600:
  _205 = *(double*)_172;
  _206 =  /*tail*/ exp(_205);
  _207 = llvm_add_u64(_183, -2);
  llvm_cbe_iv15__PHI_TEMPORARY = 0;   /* for PHI node */
  _213__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _604;

_605:
  llvm_cbe__21_manual_lcssa = llvm_cbe__21_manual_lcssa__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa_cache = llvm_cbe__21_manual_lcssa;
  _208 =  /*tail*/ fmax(((_206 + -1) / (_206 * _215)), -1);
  _209 =  /*tail*/ llvm_OC_fabs_OC_f64((_190 + 1));
  if (((((int64_t)_189) > ((int64_t)UINT64_C(0))) & (llvm_fcmp_ogt(_209, _190)))) {
    goto _606;
  } else {
    _249__PHI_TEMPORARY = _208;   /* for PHI node */
    goto _607;
  }

_606:
  _210 = -(_206);
  llvm_cbe__21_manual_lcssa90_cache = ((void*)/*NULL*/0);
  llvm_cbe__21_manual_lcssa95_cache = ((void*)/*NULL*/0);
  _211 = llvm_add_u64((llvm_add_u64(_183, -2)), 1);
  _212 = llvm_mul_u64(_211, 1);
  llvm_cbe__21_manual_lcssa111_cache = ((void*)/*NULL*/0);
  llvm_cbe__cache119 = ((void*)/*NULL*/0);
  llvm_cbe_iv17__PHI_TEMPORARY = 0;   /* for PHI node */
  _216__PHI_TEMPORARY = _208;   /* for PHI node */
  goto _608;

  do {     /* Syntactic loop '' to make GCC happy */
_604:
  llvm_cbe_iv15 = llvm_cbe_iv15__PHI_TEMPORARY;
  _213 = _213__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next16 = llvm_add_u64(llvm_cbe_iv15, 1);
  _214 = *(double*)(((&((double*)_193)[((int64_t)llvm_cbe_iv_2e_next16)])));
  _215 = _213 + ((_214 * (((double)(uint64_t)llvm_cbe_iv_2e_next16))) / _199);
  if (((llvm_add_u64(llvm_cbe_iv_2e_next16, 1)) == _183)) {
    llvm_cbe__21_manual_lcssa__PHI_TEMPORARY = _215;   /* for PHI node */
    goto _605;
  } else {
    llvm_cbe_iv15__PHI_TEMPORARY = llvm_cbe_iv_2e_next16;   /* for PHI node */
    _213__PHI_TEMPORARY = _215;   /* for PHI node */
    goto _604;
  }

  } while (1); /* end of syntactic loop '' */
  do {     /* Syntactic loop '' to make GCC happy */
_608:
  llvm_cbe_iv17 = llvm_cbe_iv17__PHI_TEMPORARY;
  _216 = _216__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next18 = llvm_add_u64(llvm_cbe_iv17, 1);
  _217 = llvm_cbe__cache119;
  _218 = llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next18);
  if (((((uint64_t)_218) < ((uint64_t)UINT64_C(3))) & ((llvm_cbe_iv_2e_next18 & 1) != UINT64_C(0)))) {
    goto llvm_cbe_grow_2e_i;
  } else {
    _223__PHI_TEMPORARY = _217;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit;
  }

llvm_cbe_grow_2e_i:
  _219 = llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next18, 1);
  _220 = 8 << (llvm_sub_u64(64, _219));
  _221 = llvm_select_u64((llvm_cbe_iv_2e_next18 == UINT64_C(1)), 0, (llvm_lshr_u64(_220, 1)));
  _222 = realloc(_217, _220);
  _223__PHI_TEMPORARY = _222;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit;

llvm_cbe___enzyme_exponentialallocation_2e_exit:
  _223 = _223__PHI_TEMPORARY;
  llvm_cbe__cache119 = _223;
  _224 = llvm_cbe__cache119;
  *(double*)(((&((double*)_224)[((int64_t)llvm_cbe_iv17)]))) = _216;
  _225 = llvm_cbe__21_manual_lcssa111_cache;
  _226 = llvm_mul_u64(8, _212);
  _227 = llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next18);
  if (((((uint64_t)_227) < ((uint64_t)UINT64_C(3))) & ((llvm_cbe_iv_2e_next18 & 1) != UINT64_C(0)))) {
    goto llvm_cbe_grow_2e_i380;
  } else {
    _232__PHI_TEMPORARY = _225;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit381;
  }

llvm_cbe_grow_2e_i380:
  _228 = llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next18, 1);
  _229 = _226 << (llvm_sub_u64(64, _228));
  _230 = llvm_select_u64((llvm_cbe_iv_2e_next18 == UINT64_C(1)), 0, (llvm_lshr_u64(_229, 1)));
  _231 = realloc(_225, _229);
  _232__PHI_TEMPORARY = _231;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit381;

llvm_cbe___enzyme_exponentialallocation_2e_exit381:
  _232 = _232__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa111_cache = _232;
  _233 = llvm_cbe__21_manual_lcssa95_cache;
  _234 = llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next18);
  if (((((uint64_t)_234) < ((uint64_t)UINT64_C(3))) & ((llvm_cbe_iv_2e_next18 & 1) != UINT64_C(0)))) {
    goto llvm_cbe_grow_2e_i382;
  } else {
    _239__PHI_TEMPORARY = _233;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit383;
  }

llvm_cbe_grow_2e_i382:
  _235 = llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next18, 1);
  _236 = 8 << (llvm_sub_u64(64, _235));
  _237 = llvm_select_u64((llvm_cbe_iv_2e_next18 == UINT64_C(1)), 0, (llvm_lshr_u64(_236, 1)));
  _238 = realloc(_233, _236);
  _239__PHI_TEMPORARY = _238;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit383;

llvm_cbe___enzyme_exponentialallocation_2e_exit383:
  _239 = _239__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa95_cache = _239;
  _240 = llvm_cbe__21_manual_lcssa90_cache;
  _241 = llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next18);
  if (((((uint64_t)_241) < ((uint64_t)UINT64_C(3))) & ((llvm_cbe_iv_2e_next18 & 1) != UINT64_C(0)))) {
    goto llvm_cbe_grow_2e_i384;
  } else {
    _246__PHI_TEMPORARY = _240;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit385;
  }

llvm_cbe_grow_2e_i384:
  _242 = llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next18, 1);
  _243 = 8 << (llvm_sub_u64(64, _242));
  _244 = llvm_select_u64((llvm_cbe_iv_2e_next18 == UINT64_C(1)), 0, (llvm_lshr_u64(_243, 1)));
  _245 = realloc(_240, _243);
  _246__PHI_TEMPORARY = _245;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit385;

llvm_cbe___enzyme_exponentialallocation_2e_exit385:
  _246 = _246__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa90_cache = _246;
  _247 = -(_216);
  llvm_cbe__21_manual_lcssa111__PHI_TEMPORARY = _199;   /* for PHI node */
  llvm_cbe_iv19__PHI_TEMPORARY = 0;   /* for PHI node */
  _264__PHI_TEMPORARY = 0;   /* for PHI node */
  _265__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _609;

  do {     /* Syntactic loop '' to make GCC happy */
_609:
  llvm_cbe__21_manual_lcssa111 = llvm_cbe__21_manual_lcssa111__PHI_TEMPORARY;
  llvm_cbe_iv19 = llvm_cbe_iv19__PHI_TEMPORARY;
  _264 = _264__PHI_TEMPORARY;
  _265 = _265__PHI_TEMPORARY;
  _266 = llvm_cbe__21_manual_lcssa111_cache;
  _267 = llvm_mul_u64(_211, 1);
  *(double*)(((&((double*)_266)[((int64_t)(llvm_add_u64(llvm_cbe_iv19, (llvm_mul_u64(llvm_cbe_iv17, _211)))))]))) = llvm_cbe__21_manual_lcssa111;
  llvm_cbe_iv_2e_next20 = llvm_add_u64(llvm_cbe_iv19, 1);
  _268 = *(double*)(((&((double*)_193)[((int64_t)llvm_cbe_iv_2e_next20)])));
  _269 = ((double)(uint64_t)llvm_cbe_iv_2e_next20);
  _270 =  /*tail*/ exp((_247 * _269));
  _271 = (_268 / _199) * _270;
  _272 = _265 + _271;
  _273 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_271, _269, _264);
  if (((llvm_add_u64(llvm_cbe_iv_2e_next20, 1)) == _183)) {
    llvm_cbe__21_manual_lcssa95__PHI_TEMPORARY = _272;   /* for PHI node */
    llvm_cbe__21_manual_lcssa90__PHI_TEMPORARY = _273;   /* for PHI node */
    goto _610;
  } else {
    llvm_cbe__21_manual_lcssa111__PHI_TEMPORARY = _199;   /* for PHI node */
    llvm_cbe_iv19__PHI_TEMPORARY = llvm_cbe_iv_2e_next20;   /* for PHI node */
    _264__PHI_TEMPORARY = _273;   /* for PHI node */
    _265__PHI_TEMPORARY = _272;   /* for PHI node */
    goto _609;
  }

  } while (1); /* end of syntactic loop '' */
_610:
  llvm_cbe__21_manual_lcssa95 = llvm_cbe__21_manual_lcssa95__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa90 = llvm_cbe__21_manual_lcssa90__PHI_TEMPORARY;
  _258 = llvm_cbe__21_manual_lcssa90_cache;
  *(double*)(((&((double*)_258)[((int64_t)llvm_cbe_iv17)]))) = llvm_cbe__21_manual_lcssa90;
  _259 = llvm_cbe__21_manual_lcssa95_cache;
  *(double*)(((&((double*)_259)[((int64_t)llvm_cbe_iv17)]))) = llvm_cbe__21_manual_lcssa95;
  _260 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_206, _272, -1);
  _261 = _260 / (_273 * _210);
  _262 = _216 - _261;
  _263 =  /*tail*/ llvm_OC_fabs_OC_f64(_261);
  if ((llvm_select_llvm_cbe_bool((((int64_t)llvm_cbe_iv_2e_next18) < ((int64_t)_189)), (llvm_fcmp_ogt(_263, _190)), 0))) {
    llvm_cbe_iv17__PHI_TEMPORARY = llvm_cbe_iv_2e_next18;   /* for PHI node */
    _216__PHI_TEMPORARY = _262;   /* for PHI node */
    goto _608;
  } else {
    _248__PHI_TEMPORARY = llvm_cbe_iv17;   /* for PHI node */
    goto llvm_cbe__2e_loopexit8;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit8:
  _248 = _248__PHI_TEMPORARY;
  llvm_cbe_loopLimit_cache = _248;
  _249__PHI_TEMPORARY = _262;   /* for PHI node */
  goto _607;

_607:
  _249 = _249__PHI_TEMPORARY;
  _250 = llvm_add_u64(_181, _177);
  _251 = _250 << 3;
  llvm_cbe__27_mi =  /*tail*/ malloc(_251);
  _252 = memset(llvm_cbe__27_mi, 0, _251);
  _253 =  /*tail*/ malloc(_251);
  llvm_cbe__27_ipg = ((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)]));
  _254 = *(double*)(((&((uint8_t*)_172)[((int64_t)8)])));
  _255 =  /*tail*/ llvm_OC_fmuladd_OC_f64((-(_249)), (((double)(uint64_t)_181)), _254);
  _256 =  /*tail*/ exp(_255);
  *(double*)_253 = _256;
  llvm_cbe__cache78 = _253;
  llvm_cbe__cache = _249;
  llvm_cbe__27_mi_cache = llvm_cbe__27_mi;
  if ((((int64_t)_181) > ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_preheader6;
  } else {
    goto _611;
  }

llvm_cbe__2e_preheader6:
  _257 = llvm_add_u64(_181, -2);
  llvm_cbe_iv21__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _612;

llvm_cbe__2e_loopexit7:
  goto _611;

_611:
  if ((((int64_t)_177) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe__2e_preheader4;
  } else {
    goto _613;
  }

llvm_cbe__2e_preheader4:
  _274 = llvm_sub_u64(_181, _183);
  llvm_cbe_smax41 = llvm_OC_smax_OC_i64(_250, (llvm_add_u64(_181, 1)));
  _275 = llvm_add_u64(_181, -2);
  _276 = llvm_add_u64((llvm_sub_u64((llvm_add_u64(llvm_cbe_smax41, -1)), _181)), 1);
  llvm_cbe__malloccache =  /*tail*/ malloc((llvm_mul_u64(_276, 8)));
  llvm_cbe__cache169 = llvm_cbe__malloccache;
  llvm_cbe__21_manual_lcssa193_malloccache =  /*tail*/ malloc((llvm_mul_u64(_276, 8)));
  llvm_cbe__21_manual_lcssa193_cache = llvm_cbe__21_manual_lcssa193_malloccache;
  llvm_cbe_iv23__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _614;

  do {     /* Syntactic loop '' to make GCC happy */
_612:
  llvm_cbe_iv21 = llvm_cbe_iv21__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next22 = llvm_add_u64(llvm_cbe_iv21, 1);
  _277 = ((&((double*)_253)[((int64_t)llvm_cbe_iv_2e_next22)]));
  llvm_cbe__27_ipg139 = ((&((uint8_t*)(((&((double*)llvm_cbe__27_mi)[((int64_t)llvm_cbe_iv_2e_next22)]))))[((int64_t)-8)]));
  _278 = *(double*)(((&((uint8_t*)_277)[((int64_t)-8)])));
  _279 =  /*tail*/ exp(_249);
  *(double*)_277 = (_278 * _279);
  if (((llvm_add_u64(llvm_cbe_iv_2e_next22, 1)) == _181)) {
    goto llvm_cbe__2e_loopexit7;
  } else {
    llvm_cbe_iv21__PHI_TEMPORARY = llvm_cbe_iv_2e_next22;   /* for PHI node */
    goto _612;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit5:
  goto _613;

_613:
  _280 =  /*tail*/ llvm_OC_smin_OC_i64(_185, _187);
  if ((((int64_t)_280) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe__2e_preheader;
  } else {
    goto _615;
  }

llvm_cbe__2e_preheader:
  _281 = llvm_add_u64(_280, -1);
  llvm_cbe_iv27__PHI_TEMPORARY = 0;   /* for PHI node */
  _296__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _616;

  do {     /* Syntactic loop '' to make GCC happy */
_614:
  llvm_cbe_iv23 = llvm_cbe_iv23__PHI_TEMPORARY;
  llvm_cbe_smax42 = llvm_OC_smax_OC_i64((llvm_add_u64(_274, llvm_cbe_iv23)), -1);
  _282 = llvm_sub_u64((llvm_add_u64(_275, llvm_cbe_iv23)), llvm_cbe_smax42);
  llvm_cbe_smax = llvm_OC_smax_OC_i64((llvm_add_u64(_274, llvm_cbe_iv23)), -1);
  _283 = llvm_add_u64(llvm_cbe_smax, 1);
  _284 = llvm_add_u64(_181, llvm_cbe_iv23);
  _285 =  /*tail*/ llvm_OC_smax_OC_i64((llvm_sub_u64(_284, _183)), -1);
  if ((((int64_t)(llvm_add_u64(_285, 1))) < ((int64_t)_284))) {
    goto llvm_cbe__2e_preheader2;
  } else {
    _287__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _617;
  }

llvm_cbe__2e_preheader2:
  _286 = llvm_cbe__21_manual_lcssa193_cache;
  llvm_cbe__21_manual_lcssa193_malloccache199 =  /*tail*/ malloc((llvm_mul_u64((llvm_add_u64(_282, 1)), 8)));
  *(void**)(((&((void**)_286)[((int64_t)llvm_cbe_iv23)]))) = llvm_cbe__21_manual_lcssa193_malloccache199;
  llvm_cbe__21_manual_lcssa193__PHI_TEMPORARY = _199;   /* for PHI node */
  llvm_cbe_iv25__PHI_TEMPORARY = 0;   /* for PHI node */
  _289__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _618;

  do {     /* Syntactic loop '' to make GCC happy */
_618:
  llvm_cbe__21_manual_lcssa193 = llvm_cbe__21_manual_lcssa193__PHI_TEMPORARY;
  llvm_cbe_iv25 = llvm_cbe_iv25__PHI_TEMPORARY;
  _289 = _289__PHI_TEMPORARY;
  _290 = llvm_cbe__21_manual_lcssa193_cache;
  _291 = *(void**)(((&((void**)_290)[((int64_t)llvm_cbe_iv23)])));
  *(double*)(((&((double*)_291)[((int64_t)llvm_cbe_iv25)]))) = llvm_cbe__21_manual_lcssa193;
  _292 = llvm_add_u64(_283, llvm_cbe_iv25);
  llvm_cbe__27_ipg244 = ((&((double*)llvm_cbe__27_mi)[((int64_t)_292)]));
  _293 = *(double*)(((&((double*)_253)[((int64_t)_292)])));
  _294 = *(double*)(((&((double*)_193)[((int64_t)(llvm_sub_u64(_284, _292)))])));
  _295 = _289 + ((_293 * _294) / _199);
  if ((((int64_t)(llvm_add_u64(_292, 1))) < ((int64_t)_284))) {
    llvm_cbe__21_manual_lcssa193__PHI_TEMPORARY = _199;   /* for PHI node */
    llvm_cbe_iv25__PHI_TEMPORARY = (llvm_add_u64(llvm_cbe_iv25, 1));   /* for PHI node */
    _289__PHI_TEMPORARY = _295;   /* for PHI node */
    goto _618;
  } else {
    goto llvm_cbe__2e_loopexit3;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit3:
  _287__PHI_TEMPORARY = _295;   /* for PHI node */
  goto _617;

_617:
  _287 = _287__PHI_TEMPORARY;
  llvm_cbe__27_ipg163 = ((&((double*)llvm_cbe__27_mi)[((int64_t)_284)]));
  *(double*)(((&((double*)_253)[((int64_t)_284)]))) = (_206 * _287);
  _288 = llvm_cbe__cache169;
  *(double*)(((&((double*)_288)[((int64_t)llvm_cbe_iv23)]))) = _287;
  if ((((int64_t)(llvm_add_u64(_284, 1))) < ((int64_t)_250))) {
    llvm_cbe_iv23__PHI_TEMPORARY = (llvm_add_u64(llvm_cbe_iv23, 1));   /* for PHI node */
    goto _614;
  } else {
    goto llvm_cbe__2e_loopexit5;
  }

  } while (1); /* end of syntactic loop '' */
_615:
  llvm_cbe__cache282 = 0;
  if ((_280 == UINT64_C(0))) {
    _302__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _619;
  } else {
    _299__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _620;
  }

  do {     /* Syntactic loop '' to make GCC happy */
_616:
  llvm_cbe_iv27 = llvm_cbe_iv27__PHI_TEMPORARY;
  _296 = _296__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next28 = llvm_add_u64(llvm_cbe_iv27, 1);
  _297 = *(double*)(((&((double*)_194)[((int64_t)llvm_cbe_iv27)])));
  _298 = _296 + _297;
  if ((llvm_cbe_iv_2e_next28 == _280)) {
    goto llvm_cbe__2e_loopexit1;
  } else {
    llvm_cbe_iv27__PHI_TEMPORARY = llvm_cbe_iv_2e_next28;   /* for PHI node */
    _296__PHI_TEMPORARY = _298;   /* for PHI node */
    goto _616;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit1:
  _299__PHI_TEMPORARY = _298;   /* for PHI node */
  goto _620;

_620:
  _299 = _299__PHI_TEMPORARY;
  _300 =  /*tail*/ log((_299 / (((double)(int64_t)_280))));
  _301 =  /*tail*/ fmax(0, _300);
  llvm_cbe__cache282 = 1;
  _302__PHI_TEMPORARY = _301;   /* for PHI node */
  goto _619;

_619:
  _302 = _302__PHI_TEMPORARY;
  _303 = *(double*)(((&((uint8_t*)_174)[((int64_t)64)])));
  _304 = (_205 - _303) / _191;
  llvm_cbe__cache272 = ((_254 - _302) / _192);
  if ((((int64_t)_185) > ((int64_t)UINT64_C(0)))) {
    goto _621;
  } else {
    goto _622;
  }

_621:
  llvm_cbe__27_ipg297 = ((&((uint8_t*)(((&((double*)llvm_cbe__27_mi)[((int64_t)_181)]))))[((int64_t)-8)]));
  _305 = ((&((uint8_t*)(((&((double*)_253)[((int64_t)_181)]))))[((int64_t)-8)]));
  _306 = ((&((uint8_t*)_174)[((int64_t)88)]));
  _307 = llvm_add_u64(_185, -1);
  llvm_cbe_iv29__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _623;

llvm_cbe__2e_loopexit:
  goto _622;

_622:
  llvm_cbe__cache378 = 0;
  llvm_cbe__cache379 = 5;
  goto _587;

  do {     /* Syntactic loop '' to make GCC happy */
_623:
  llvm_cbe_iv29 = llvm_cbe_iv29__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next30 = llvm_add_u64(llvm_cbe_iv29, 1);
  _308 = *(double*)(((&((double*)_195)[((int64_t)llvm_cbe_iv29)])));
  _309 = ((int64_t)_308);
  llvm_cbe__27_ipg298 = ((&((double*)llvm_cbe__27_ipg297)[((int64_t)_309)]));
  _310 = *(double*)(((&((double*)_305)[((int64_t)_309)])));
  _311 = *(double*)(((&((double*)_194)[((int64_t)llvm_cbe_iv29)])));
  if ((llvm_fcmp_oeq(_311, 0))) {
    goto _624;
  } else {
    goto _625;
  }

_625:
  goto _626;

_624:
  goto _626;

_626:
  _312 = *(double*)_306;
  if ((llvm_cbe_iv_2e_next30 == _185)) {
    goto llvm_cbe__2e_loopexit;
  } else {
    llvm_cbe_iv29__PHI_TEMPORARY = llvm_cbe_iv_2e_next30;   /* for PHI node */
    goto _623;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit9:
  _313 = _313__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa367 = llvm_cbe__21_manual_lcssa367__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa366 = llvm_cbe__21_manual_lcssa366__PHI_TEMPORARY;
  llvm_cbe__21_manual_lcssa365 = llvm_cbe__21_manual_lcssa365__PHI_TEMPORARY;
  llvm_cbe_loopLimit_cache373 = _313;
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 6;
  goto _587;

llvm_cbe__2e_loopexit12:
  llvm_cbe__cache378 = 1;
  llvm_cbe__cache379 = 7;
  goto _587;

_587:
  goto llvm_cbe_invert40;

llvm_cbe_invert:
  return;
llvm_cbe_invert1:
  goto llvm_cbe_invert;

llvm_cbe_invert2:
  goto llvm_cbe_invert1;

llvm_cbe_invert3:
  goto llvm_cbe_invert2;

llvm_cbe_invert4:
  goto llvm_cbe_invert3;

llvm_cbe_invert5:
  goto llvm_cbe_invert4;

llvm_cbe_invert6:
  goto llvm_cbe_invert5;

llvm_cbe_invert7:
  goto llvm_cbe_invert6;

llvm_cbe_invert_2e_preheader11:
  goto llvm_cbe_invert7;

llvm_cbe_invert8:
  _314 = llvm_cbe_iv_27_ac;
  _315 = (_314 == UINT64_C(0)) ^ 1;
  if ((_314 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader11;
  } else {
    goto llvm_cbe_incinvert8;
  }

llvm_cbe_incinvert8:
  _316 = llvm_cbe_iv_27_ac;
  llvm_cbe_iv_27_ac = (llvm_add_u64(_316, -1));
  goto llvm_cbe_invert9;

llvm_cbe_invert9:
  goto llvm_cbe_invert8;

llvm_cbe_invert10:
  goto llvm_cbe_mergeinvert8_;

llvm_cbe_mergeinvert8_:
  llvm_cbe_iv_27_ac = 0;
  goto llvm_cbe_invert9;

llvm_cbe_invert11:
  goto llvm_cbe_invert10;

llvm_cbe_invert12:
  goto llvm_cbe_invert11;

llvm_cbe_invert13:
  goto llvm_cbe_invert15;

llvm_cbe_invert14:
  _317 = llvm_cbe_iv13_27_ac;
  _318 = (_317 == UINT64_C(0)) ^ 1;
  if ((_317 == UINT64_C(0))) {
    goto llvm_cbe_invert12;
  } else {
    goto llvm_cbe_incinvert14;
  }

llvm_cbe_incinvert14:
  _319 = llvm_cbe_iv13_27_ac;
  llvm_cbe_iv13_27_ac = (llvm_add_u64(_319, -1));
  goto llvm_cbe_invert13;

llvm_cbe_invert15:
  goto llvm_cbe_invert14;

llvm_cbe_invert_2e_loopexit10:
  goto llvm_cbe_mergeinvert14__2e_loopexit10;

llvm_cbe_mergeinvert14__2e_loopexit10:
  llvm_cbe_iv13_27_ac = 0;
  goto llvm_cbe_invert13;

llvm_cbe_invert16:
  _320 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = 0;
  llvm_cbe__unwrap = *(double*)_172;
  _321 = exp(llvm_cbe__unwrap);
  _322 = llvm_cbe__27_de44;
  llvm_cbe__27_de44 = (_322 + (_320 * _321));
  _323 = llvm_cbe__27_de44;
  llvm_cbe__27_de44 = 0;
  _324 = *(double*)llvm_cbe__27_;
  *(double*)llvm_cbe__27_ = (_324 + _323);
  llvm_cbe__unwrap46 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  if ((((int64_t)(((int64_t)llvm_cbe__unwrap46))) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert_2e_loopexit10;
  } else {
    goto llvm_cbe_invert11;
  }

llvm_cbe_invert17:
  _325 = llvm_cbe__27_de49;
  llvm_cbe__27_de49 = 0;
  llvm_cbe__unwrap50 = *(double*)_172;
  _326 =  /*tail*/ exp(llvm_cbe__unwrap50);
  llvm_cbe__unwrap51 = _326 + -1;
  _327 = llvm_cbe__21_manual_lcssa_cache;
  llvm_cbe__unwrap52 = _326 * _327;
  _328 = llvm_select_f64((llvm_fcmp_olt((llvm_cbe__unwrap51 / llvm_cbe__unwrap52), -1)), 0, _325);
  _329 = llvm_cbe__27_de54;
  llvm_cbe__27_de54 = (llvm_select_f64((llvm_fcmp_olt((llvm_cbe__unwrap51 / llvm_cbe__unwrap52), -1)), _329, (_329 + _325)));
  _330 = llvm_cbe__27_de54;
  llvm_cbe__27_de54 = 0;
  _331 = llvm_cbe__27_de55;
  llvm_cbe__27_de55 = (_331 + (_330 / llvm_cbe__unwrap52));
  _332 = llvm_cbe__27_de56;
  llvm_cbe__27_de56 = (_332 + (-(((_330 / llvm_cbe__unwrap52) * (llvm_cbe__unwrap51 / llvm_cbe__unwrap52)))));
  _333 = llvm_cbe__27_de56;
  llvm_cbe__27_de56 = 0;
  _334 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = (_334 + (_333 * _327));
  _335 = llvm_cbe__27_de55;
  llvm_cbe__27_de55 = 0;
  _336 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = (_336 + _335);
  llvm_cbe__unwrap58 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  llvm_cbe__unwrap60 = llvm_add_u64((((int64_t)llvm_cbe__unwrap58)), -2);
  goto llvm_cbe_mergeinvert19_;

llvm_cbe_mergeinvert19_:
  llvm_cbe_iv15_27_ac = llvm_cbe__unwrap60;
  goto llvm_cbe_invert19;

llvm_cbe_invert18:
  _337 = llvm_cbe__27_de61;
  llvm_cbe__27_de61 = 0;
  _338 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = (_338 + (-(_337)));
  _339 = llvm_cbe_iv17_27_ac;
  llvm_cbe_forfree = llvm_cbe__21_manual_lcssa90_cache;
   /*tail*/ free(llvm_cbe_forfree);
  _340 = llvm_cbe_iv17_27_ac;
  llvm_cbe_forfree96 = llvm_cbe__21_manual_lcssa95_cache;
   /*tail*/ free(llvm_cbe_forfree96);
  _341 = llvm_cbe_iv17_27_ac;
  _342 = llvm_cbe_iv19_27_ac;
  llvm_cbe_forfree112 = llvm_cbe__21_manual_lcssa111_cache;
   /*tail*/ free(llvm_cbe_forfree112);
  _343 = llvm_cbe_iv17_27_ac;
  llvm_cbe_forfree120 = llvm_cbe__cache119;
   /*tail*/ free(llvm_cbe_forfree120);
  goto llvm_cbe_invert17;

  do {     /* Syntactic loop 'invert19' to make GCC happy */
llvm_cbe_invert19:
  _344 = llvm_cbe_iv15_27_ac;
  _345 = (_344 == UINT64_C(0)) ^ 1;
  if ((_344 == UINT64_C(0))) {
    goto llvm_cbe_invert16;
  } else {
    goto llvm_cbe_incinvert19;
  }

llvm_cbe_incinvert19:
  _346 = llvm_cbe_iv15_27_ac;
  llvm_cbe_iv15_27_ac = (llvm_add_u64(_346, -1));
  goto llvm_cbe_invert19;

  } while (1); /* end of syntactic loop 'invert19' */
llvm_cbe_invert_2e_loopexit8:
  _356 = llvm_cbe_loopLimit_cache;
  goto llvm_cbe_mergeinvert20__2e_loopexit8;

llvm_cbe_mergeinvert20__2e_loopexit8:
  llvm_cbe_iv17_27_ac = _356;
  goto llvm_cbe_invert22;

llvm_cbe_invert21:
  _357 = llvm_cbe__27_mi_cache;
  _358 = *(double*)_357;
  *(double*)_357 = 0;
  _359 = llvm_cbe__27_de66;
  llvm_cbe__27_de66 = (_359 + _358);
  _360 = llvm_cbe__27_de66;
  llvm_cbe__27_de66 = 0;
  _361 = llvm_cbe__cache;
  llvm_cbe__unwrap69 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap71 = ((double)(uint64_t)(((int64_t)llvm_cbe__unwrap69)));
  llvm_cbe__unwrap73 = *(double*)(((&((uint8_t*)_172)[((int64_t)8)])));
  _362 =  /*tail*/ llvm_OC_fmuladd_OC_f64((-(_361)), llvm_cbe__unwrap71, llvm_cbe__unwrap73);
  _363 = exp(_362);
  _364 = llvm_cbe__27_de74;
  llvm_cbe__27_de74 = (_364 + (_360 * _363));
  _365 = llvm_cbe__27_de74;
  llvm_cbe__27_de74 = 0;
  _366 = llvm_cbe__27_de75;
  llvm_cbe__27_de75 = (_366 + (_365 * llvm_cbe__unwrap71));
  _367 = llvm_cbe__27_de76;
  llvm_cbe__27_de76 = (_367 + _365);
  _368 = llvm_cbe__27_de75;
  llvm_cbe__27_de75 = 0;
  _369 = llvm_cbe__27_de77;
  llvm_cbe__27_de77 = (_369 + (-(_368)));
  _370 = llvm_cbe__27_de76;
  llvm_cbe__27_de76 = 0;
  llvm_cbe__27_ipg_unwrap = ((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)]));
  _371 = *(double*)llvm_cbe__27_ipg_unwrap;
  *(double*)llvm_cbe__27_ipg_unwrap = (_371 + _370);
  free(_357);
  _372 = llvm_cbe__cache78;
  free(_372);
  _373 = llvm_cbe__27_de77;
  llvm_cbe__27_de77 = 0;
  llvm_cbe__unwrap81 = *(double*)(((&((uint8_t*)_174)[((int64_t)48)])));
  llvm_cbe__unwrap85 = *(double*)(((&((uint8_t*)_174)[((int64_t)56)])));
  _374 =  /*tail*/ llvm_OC_fabs_OC_f64((llvm_cbe__unwrap85 + 1));
  llvm_cbe__unwrap88 = (((int64_t)(((int64_t)llvm_cbe__unwrap81))) > ((int64_t)UINT64_C(0))) & (llvm_fcmp_ogt(_374, llvm_cbe__unwrap85));
  _375 = llvm_select_f64(llvm_cbe__unwrap88, _373, 0);
  _376 = llvm_cbe__27_de64;
  llvm_cbe__27_de64 = (llvm_select_f64(llvm_cbe__unwrap88, (_376 + _373), _376));
  _377 = llvm_select_f64((llvm_cbe__unwrap88 ^ 1), _373, 0);
  _378 = llvm_cbe__27_de49;
  llvm_cbe__27_de49 = (llvm_select_f64(llvm_cbe__unwrap88, _378, (_378 + _373)));
  if (llvm_cbe__unwrap88) {
    goto llvm_cbe_invert_2e_loopexit8;
  } else {
    goto llvm_cbe_invert17;
  }

llvm_cbe_invert_2e_preheader6:
  goto llvm_cbe_invert21;

  do {     /* Syntactic loop 'invert22' to make GCC happy */
llvm_cbe_invert22:
  _379 = llvm_cbe__27_de64;
  llvm_cbe__27_de64 = 0;
  _380 = llvm_cbe__27_de63;
  llvm_cbe__27_de63 = (_380 + _379);
  _381 = llvm_cbe__27_de89;
  llvm_cbe__27_de89 = (_381 + (-(_379)));
  _382 = llvm_cbe__27_de89;
  llvm_cbe__27_de89 = 0;
  _383 = llvm_cbe_iv17_27_ac;
  _384 = llvm_cbe__21_manual_lcssa90_cache;
  _385 = *(double*)(((&((double*)_384)[((int64_t)_383)])));
  llvm_cbe__unwrap91 = *(double*)_172;
  _386 =  /*tail*/ exp(llvm_cbe__unwrap91);
  llvm_cbe__unwrap92 = -(_386);
  llvm_cbe__unwrap93 = _385 * llvm_cbe__unwrap92;
  _387 = llvm_cbe__27_de94;
  llvm_cbe__27_de94 = (_387 + (_382 / llvm_cbe__unwrap93));
  _388 = llvm_cbe_iv17_27_ac;
  _389 = llvm_cbe__21_manual_lcssa95_cache;
  _390 = *(double*)(((&((double*)_389)[((int64_t)_388)])));
  _391 =  /*tail*/ llvm_OC_fmuladd_OC_f64(_386, _390, -1);
  _392 = llvm_cbe__27_de97;
  llvm_cbe__27_de97 = (_392 + (-(((_382 / llvm_cbe__unwrap93) * (_391 / llvm_cbe__unwrap93)))));
  _393 = llvm_cbe__27_de97;
  llvm_cbe__27_de97 = 0;
  _394 = llvm_cbe__27_de98;
  llvm_cbe__27_de98 = (_394 + (_393 * llvm_cbe__unwrap92));
  _395 = llvm_cbe_iv17_27_ac;
  _396 = llvm_cbe__27_de61;
  llvm_cbe__27_de61 = (_396 + (_393 * _385));
  _397 = llvm_cbe__27_de94;
  llvm_cbe__27_de94 = 0;
  _398 = llvm_cbe_iv17_27_ac;
  _399 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = (_399 + (_397 * _390));
  _400 = llvm_cbe__27_de99;
  llvm_cbe__27_de99 = (_400 + (_397 * _386));
  _401 = llvm_cbe_iv17_27_ac;
  llvm_cbe__unwrap101 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  llvm_cbe__unwrap103 = llvm_add_u64((((int64_t)llvm_cbe__unwrap101)), -2);
  goto llvm_cbe_mergeinvert23_;

llvm_cbe_mergeinvert23_:
  llvm_cbe_iv19_27_ac = llvm_cbe__unwrap103;
  goto llvm_cbe_invert23;

  do {     /* Syntactic loop 'invert23' to make GCC happy */
llvm_cbe_invert23:
  _402 = llvm_cbe__27_de98;
  llvm_cbe__27_de98 = 0;
  _403 = llvm_cbe_iv19_27_ac;
  _404 = llvm_cbe_iv17_27_ac;
  llvm_cbe_iv_2e_next20_unwrap = llvm_add_u64(_403, 1);
  llvm_cbe__unwrap104 = ((double)(uint64_t)llvm_cbe_iv_2e_next20_unwrap);
  _405 = llvm_cbe__27_de105;
  llvm_cbe__27_de105 = (_405 + (_402 * llvm_cbe__unwrap104));
  _406 = llvm_cbe__27_de106;
  llvm_cbe__27_de106 = (_406 + _402);
  _407 = llvm_cbe__27_de99;
  llvm_cbe__27_de99 = 0;
  _408 = llvm_cbe__27_de107;
  llvm_cbe__27_de107 = (_408 + _407);
  _409 = llvm_cbe__27_de105;
  llvm_cbe__27_de105 = (_409 + _407);
  _410 = llvm_cbe__27_de105;
  llvm_cbe__27_de105 = 0;
  _411 = llvm_cbe_iv19_27_ac;
  _412 = llvm_cbe_iv17_27_ac;
  llvm_cbe__unwrap110 = *(double*)(((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)llvm_cbe_iv_2e_next20_unwrap)])));
  llvm_cbe__unwrap114 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _413 = llvm_add_u64((llvm_add_u64((((int64_t)llvm_cbe__unwrap114)), -2)), 1);
  _414 = llvm_mul_u64(_413, 1);
  _415 = llvm_cbe__21_manual_lcssa111_cache;
  _416 = llvm_mul_u64(_413, 1);
  _417 = *(double*)(((&((double*)_415)[((int64_t)(llvm_add_u64(_411, (llvm_mul_u64(_412, _413)))))])));
  _418 = llvm_cbe__27_de118;
  llvm_cbe__27_de118 = (_418 + (_410 * (llvm_cbe__unwrap110 / _417)));
  _419 = llvm_cbe__27_de118;
  llvm_cbe__27_de118 = 0;
  _420 = llvm_cbe_iv19_27_ac;
  _421 = llvm_cbe_iv17_27_ac;
  _422 = llvm_cbe__cache119;
  _423 = *(double*)(((&((double*)_422)[((int64_t)_421)])));
  _424 = exp(((-(_423)) * llvm_cbe__unwrap104));
  _425 = llvm_cbe__27_de123;
  llvm_cbe__27_de123 = (_425 + (_419 * _424));
  _426 = llvm_cbe__27_de123;
  llvm_cbe__27_de123 = 0;
  _427 = llvm_cbe__27_de62;
  llvm_cbe__27_de62 = (_427 + (_426 * llvm_cbe__unwrap104));
  _428 = llvm_cbe__27_de106;
  llvm_cbe__27_de106 = 0;
  _429 = llvm_cbe__27_de107;
  llvm_cbe__27_de107 = 0;
  _430 = llvm_cbe_iv19_27_ac;
  _431 = (_430 == UINT64_C(0)) ^ 1;
  _432 = llvm_select_f64(_431, _428, 0);
  _433 = llvm_cbe__27_de98;
  llvm_cbe__27_de98 = (llvm_select_f64((_430 == UINT64_C(0)), _433, (_433 + _428)));
  _434 = llvm_select_f64(_431, _429, 0);
  _435 = llvm_cbe__27_de99;
  llvm_cbe__27_de99 = (llvm_select_f64((_430 == UINT64_C(0)), _435, (_435 + _429)));
  if ((_430 == UINT64_C(0))) {
    goto llvm_cbe_invert20;
  } else {
    goto llvm_cbe_incinvert23;
  }

llvm_cbe_incinvert23:
  _436 = llvm_cbe_iv19_27_ac;
  llvm_cbe_iv19_27_ac = (llvm_add_u64(_436, -1));
  goto llvm_cbe_invert23;

  } while (1); /* end of syntactic loop 'invert23' */
llvm_cbe_invert20:
  _347 = llvm_cbe__27_de62;
  llvm_cbe__27_de62 = 0;
  _348 = llvm_cbe__27_de63;
  llvm_cbe__27_de63 = (_348 + (-(_347)));
  _349 = llvm_cbe__27_de63;
  llvm_cbe__27_de63 = 0;
  _350 = llvm_cbe_iv17_27_ac;
  _351 = llvm_select_f64(((_350 == UINT64_C(0)) ^ 1), _349, 0);
  _352 = llvm_cbe__27_de64;
  llvm_cbe__27_de64 = (llvm_select_f64((_350 == UINT64_C(0)), _352, (_352 + _349)));
  _353 = llvm_select_f64((_350 == UINT64_C(0)), _349, 0);
  _354 = llvm_cbe__27_de49;
  llvm_cbe__27_de49 = (llvm_select_f64((_350 == UINT64_C(0)), (_354 + _349), _354));
  if ((_350 == UINT64_C(0))) {
    goto llvm_cbe_invert18;
  } else {
    goto llvm_cbe_incinvert20;
  }

llvm_cbe_incinvert20:
  _355 = llvm_cbe_iv17_27_ac;
  llvm_cbe_iv17_27_ac = (llvm_add_u64(_355, -1));
  goto llvm_cbe_invert22;

  } while (1); /* end of syntactic loop 'invert22' */
llvm_cbe_invert_2e_loopexit7:
  llvm_cbe__unwrap125 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap127 = llvm_add_u64((((int64_t)llvm_cbe__unwrap125)), -2);
  goto llvm_cbe_mergeinvert25__2e_loopexit7;

llvm_cbe_mergeinvert25__2e_loopexit7:
  llvm_cbe_iv21_27_ac = llvm_cbe__unwrap127;
  goto llvm_cbe_invert25;

llvm_cbe_invert24:
  llvm_cbe__unwrap129 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  if ((((int64_t)(((int64_t)llvm_cbe__unwrap129))) > ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe_invert_2e_loopexit7;
  } else {
    goto llvm_cbe_invert21;
  }

llvm_cbe_invert_2e_preheader4:
  _437 = llvm_cbe_iv23_27_ac;
  llvm_cbe_forfree170 = llvm_cbe__cache169;
   /*tail*/ free(llvm_cbe_forfree170);
  _438 = llvm_cbe_iv23_27_ac;
  llvm_cbe_forfree197 = llvm_cbe__21_manual_lcssa193_cache;
   /*tail*/ free(llvm_cbe_forfree197);
  goto llvm_cbe_invert24;

  do {     /* Syntactic loop 'invert25' to make GCC happy */
llvm_cbe_invert25:
  _439 = llvm_cbe_iv21_27_ac;
  _440 = llvm_cbe__27_mi_cache;
  llvm_cbe_iv_2e_next22_unwrap = llvm_add_u64(_439, 1);
  llvm_cbe__27_ipg132_unwrap = ((&((double*)_440)[((int64_t)llvm_cbe_iv_2e_next22_unwrap)]));
  _441 = *(double*)llvm_cbe__27_ipg132_unwrap;
  *(double*)llvm_cbe__27_ipg132_unwrap = 0;
  _442 = llvm_cbe__27_de133;
  llvm_cbe__27_de133 = (_442 + _441);
  _443 = llvm_cbe__27_de133;
  llvm_cbe__27_de133 = 0;
  _444 = llvm_cbe_iv21_27_ac;
  _445 = llvm_cbe__cache;
  _446 =  /*tail*/ exp(_445);
  _447 = llvm_cbe__27_de134;
  llvm_cbe__27_de134 = (_447 + (_443 * _446));
  _448 = llvm_cbe_iv21_27_ac;
  _449 = llvm_cbe__cache78;
  llvm_cbe__unwrap137 = *(double*)(((&((uint8_t*)(((&((double*)_449)[((int64_t)llvm_cbe_iv_2e_next22_unwrap)]))))[((int64_t)-8)])));
  _450 = llvm_cbe__27_de138;
  llvm_cbe__27_de138 = (_450 + (_443 * llvm_cbe__unwrap137));
  _451 = llvm_cbe__27_de138;
  llvm_cbe__27_de138 = 0;
  _452 = exp(_445);
  _453 = llvm_cbe__27_de77;
  llvm_cbe__27_de77 = (_453 + (_451 * _452));
  _454 = llvm_cbe__27_de134;
  llvm_cbe__27_de134 = 0;
  _455 = llvm_cbe_iv21_27_ac;
  llvm_cbe__27_ipg139_unwrap = ((&((uint8_t*)llvm_cbe__27_ipg132_unwrap)[((int64_t)-8)]));
  _456 = *(double*)llvm_cbe__27_ipg139_unwrap;
  *(double*)llvm_cbe__27_ipg139_unwrap = (_456 + _454);
  _457 = llvm_cbe_iv21_27_ac;
  _458 = (_457 == UINT64_C(0)) ^ 1;
  if ((_457 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader6;
  } else {
    goto llvm_cbe_incinvert25;
  }

llvm_cbe_incinvert25:
  _459 = llvm_cbe_iv21_27_ac;
  llvm_cbe_iv21_27_ac = (llvm_add_u64(_459, -1));
  goto llvm_cbe_invert25;

  } while (1); /* end of syntactic loop 'invert25' */
llvm_cbe_invert_2e_loopexit5:
  llvm_cbe__unwrap141 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap142 = ((int64_t)llvm_cbe__unwrap141);
  llvm_cbe__unwrap143 = *(double*)_174;
  _460 = llvm_OC_smax_OC_i64((llvm_add_u64(llvm_cbe__unwrap142, (((int64_t)llvm_cbe__unwrap143)))), (llvm_add_u64(llvm_cbe__unwrap142, 1)));
  llvm_cbe__unwrap148 = llvm_sub_u64((llvm_add_u64(_460, -1)), llvm_cbe__unwrap142);
  goto llvm_cbe_mergeinvert27__2e_loopexit5;

llvm_cbe_mergeinvert27__2e_loopexit5:
  llvm_cbe_iv23_27_ac = llvm_cbe__unwrap148;
  goto llvm_cbe_invert28;

llvm_cbe_invert26:
  llvm_cbe__unwrap149 = *(double*)_174;
  if ((((int64_t)(((int64_t)llvm_cbe__unwrap149))) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert_2e_loopexit5;
  } else {
    goto llvm_cbe_invert24;
  }

llvm_cbe_invert_2e_preheader:
  goto llvm_cbe_invert26;

  do {     /* Syntactic loop 'invert28' to make GCC happy */
llvm_cbe_invert28:
  _468 = llvm_cbe_iv23_27_ac;
  _469 = llvm_cbe__27_mi_cache;
  llvm_cbe__unwrap165 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap167 = llvm_add_u64((((int64_t)llvm_cbe__unwrap165)), _468);
  llvm_cbe__27_ipg163_unwrap = ((&((double*)_469)[((int64_t)llvm_cbe__unwrap167)]));
  _470 = *(double*)llvm_cbe__27_ipg163_unwrap;
  *(double*)llvm_cbe__27_ipg163_unwrap = 0;
  _471 = llvm_cbe__27_de168;
  llvm_cbe__27_de168 = (_471 + _470);
  _472 = llvm_cbe__27_de168;
  llvm_cbe__27_de168 = 0;
  _473 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap173 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap174 = ((int64_t)llvm_cbe__unwrap173);
  llvm_cbe__unwrap175 = *(double*)_174;
  _474 = llvm_OC_smax_OC_i64((llvm_add_u64(llvm_cbe__unwrap174, (((int64_t)llvm_cbe__unwrap175)))), (llvm_add_u64(llvm_cbe__unwrap174, 1)));
  _475 = llvm_add_u64((llvm_sub_u64((llvm_add_u64(_474, -1)), llvm_cbe__unwrap174)), 1);
  _476 = llvm_cbe__cache169;
  _477 = *(double*)(((&((double*)_476)[((int64_t)_473)])));
  _478 = llvm_cbe__27_de43;
  llvm_cbe__27_de43 = (_478 + (_472 * _477));
  _479 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap182 = *(double*)_172;
  _480 =  /*tail*/ exp(llvm_cbe__unwrap182);
  _481 = llvm_cbe__27_de183;
  llvm_cbe__27_de183 = (_481 + (_472 * _480));
  _482 = llvm_cbe__27_de183;
  llvm_cbe__27_de183 = 0;
  _483 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap186 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _484 =  /*tail*/ llvm_OC_smax_OC_i64((llvm_sub_u64(llvm_cbe__unwrap167, (((int64_t)llvm_cbe__unwrap186)))), -1);
  _485 = llvm_select_f64((((int64_t)(llvm_add_u64(_484, 1))) < ((int64_t)llvm_cbe__unwrap167)), _482, 0);
  _486 = llvm_cbe__27_de184;
  llvm_cbe__27_de184 = (llvm_select_f64((((int64_t)(llvm_add_u64(_484, 1))) < ((int64_t)llvm_cbe__unwrap167)), (_486 + _482), _486));
  if ((((int64_t)(llvm_add_u64(_484, 1))) < ((int64_t)llvm_cbe__unwrap167))) {
    goto llvm_cbe_invert_2e_loopexit3;
  } else {
    goto llvm_cbe_invert27;
  }

llvm_cbe_invert_2e_loopexit3:
  _466 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap153 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap154 = ((int64_t)llvm_cbe__unwrap153);
  llvm_cbe__unwrap158 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _467 = llvm_OC_smax_OC_i64((llvm_add_u64((llvm_sub_u64(llvm_cbe__unwrap154, (((int64_t)llvm_cbe__unwrap158)))), _466)), -1);
  llvm_cbe__unwrap162 = llvm_sub_u64((llvm_add_u64((llvm_add_u64(llvm_cbe__unwrap154, -2)), _466)), _467);
  goto llvm_cbe_mergeinvert29__2e_loopexit3;

llvm_cbe_mergeinvert29__2e_loopexit3:
  llvm_cbe_iv25_27_ac = llvm_cbe__unwrap162;
  goto llvm_cbe_invert29;

  do {     /* Syntactic loop 'invert29' to make GCC happy */
llvm_cbe_invert29:
  _487 = llvm_cbe__27_de184;
  llvm_cbe__27_de184 = 0;
  _488 = llvm_cbe__27_de191;
  llvm_cbe__27_de191 = (_488 + _487);
  _489 = llvm_cbe__27_de192;
  llvm_cbe__27_de192 = (_489 + _487);
  _490 = llvm_cbe__27_de192;
  llvm_cbe__27_de192 = 0;
  _491 = llvm_cbe_iv25_27_ac;
  _492 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap206 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap207 = ((int64_t)llvm_cbe__unwrap206);
  llvm_cbe__unwrap208 = *(double*)_174;
  _493 = llvm_OC_smax_OC_i64((llvm_add_u64(llvm_cbe__unwrap207, (((int64_t)llvm_cbe__unwrap208)))), (llvm_add_u64(llvm_cbe__unwrap207, 1)));
  _494 = llvm_add_u64((llvm_sub_u64((llvm_add_u64(_493, -1)), llvm_cbe__unwrap207)), 1);
  _495 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap215 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap216 = ((int64_t)llvm_cbe__unwrap215);
  llvm_cbe__unwrap220 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _496 = llvm_OC_smax_OC_i64((llvm_add_u64((llvm_sub_u64(llvm_cbe__unwrap216, (((int64_t)llvm_cbe__unwrap220)))), _495)), -1);
  _497 = llvm_add_u64((llvm_sub_u64((llvm_add_u64((llvm_add_u64(llvm_cbe__unwrap216, -2)), _495)), _496)), 1);
  _498 = llvm_cbe__21_manual_lcssa193_cache;
  _499 = *(void**)(((&((void**)_498)[((int64_t)_492)])));
  _500 = *(double*)(((&((double*)_499)[((int64_t)_491)])));
  _501 = llvm_cbe__27_de227;
  llvm_cbe__27_de227 = (_501 + (_490 / _500));
  _502 = llvm_cbe__27_de227;
  llvm_cbe__27_de227 = 0;
  _503 = llvm_cbe_iv25_27_ac;
  _504 = llvm_cbe_iv23_27_ac;
  llvm_cbe__unwrap230 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap231 = ((int64_t)llvm_cbe__unwrap230);
  llvm_cbe__unwrap234 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _505 = llvm_OC_smax_OC_i64((llvm_add_u64((llvm_sub_u64(llvm_cbe__unwrap231, (((int64_t)llvm_cbe__unwrap234)))), _504)), -1);
  llvm_cbe__unwrap239 = llvm_add_u64((llvm_add_u64(_505, 1)), _503);
  llvm_cbe__unwrap242 = *(double*)(((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)(llvm_sub_u64((llvm_add_u64(llvm_cbe__unwrap231, _504)), llvm_cbe__unwrap239)))])));
  _506 = llvm_cbe__27_de243;
  llvm_cbe__27_de243 = (_506 + (_502 * llvm_cbe__unwrap242));
  _507 = llvm_cbe__27_de243;
  llvm_cbe__27_de243 = 0;
  _508 = llvm_cbe_iv25_27_ac;
  _509 = llvm_cbe_iv23_27_ac;
  _510 = llvm_cbe__27_mi_cache;
  llvm_cbe__27_ipg244_unwrap = ((&((double*)_510)[((int64_t)llvm_cbe__unwrap239)]));
  _511 = *(double*)llvm_cbe__27_ipg244_unwrap;
  *(double*)llvm_cbe__27_ipg244_unwrap = (_511 + _507);
  _512 = llvm_cbe__27_de191;
  llvm_cbe__27_de191 = 0;
  _513 = llvm_cbe_iv25_27_ac;
  _514 = llvm_select_f64(((_513 == UINT64_C(0)) ^ 1), _512, 0);
  _515 = llvm_cbe__27_de184;
  llvm_cbe__27_de184 = (llvm_select_f64((_513 == UINT64_C(0)), _515, (_515 + _512)));
  if ((_513 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader2;
  } else {
    goto llvm_cbe_incinvert29;
  }

llvm_cbe_incinvert29:
  _516 = llvm_cbe_iv25_27_ac;
  llvm_cbe_iv25_27_ac = (llvm_add_u64(_516, -1));
  goto llvm_cbe_invert29;

  } while (1); /* end of syntactic loop 'invert29' */
llvm_cbe_invert_2e_preheader2:
  _464 = llvm_cbe_iv23_27_ac;
  _465 = llvm_cbe_iv25_27_ac;
  llvm_cbe__unwrap200 = llvm_cbe__21_manual_lcssa193_cache;
  llvm_cbe_forfree202 = *(void**)(((&((void**)llvm_cbe__unwrap200)[((int64_t)_464)])));
   /*tail*/ free(llvm_cbe_forfree202);
  goto llvm_cbe_invert27;

llvm_cbe_invert27:
  _461 = llvm_cbe_iv23_27_ac;
  _462 = (_461 == UINT64_C(0)) ^ 1;
  if ((_461 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader4;
  } else {
    goto llvm_cbe_incinvert27;
  }

llvm_cbe_incinvert27:
  _463 = llvm_cbe_iv23_27_ac;
  llvm_cbe_iv23_27_ac = (llvm_add_u64(_463, -1));
  goto llvm_cbe_invert28;

  } while (1); /* end of syntactic loop 'invert28' */
llvm_cbe_invert30:
  goto llvm_cbe_invert26;

  do {     /* Syntactic loop 'invert31' to make GCC happy */
llvm_cbe_invert31:
  _517 = llvm_cbe_iv27_27_ac;
  _518 = (_517 == UINT64_C(0)) ^ 1;
  if ((_517 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader;
  } else {
    goto llvm_cbe_incinvert31;
  }

llvm_cbe_incinvert31:
  _519 = llvm_cbe_iv27_27_ac;
  llvm_cbe_iv27_27_ac = (llvm_add_u64(_519, -1));
  goto llvm_cbe_invert31;

  } while (1); /* end of syntactic loop 'invert31' */
llvm_cbe_invert_2e_loopexit1:
  llvm_cbe__unwrap246 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  llvm_cbe__unwrap249 = *(double*)(((&((uint8_t*)_174)[((int64_t)40)])));
  _520 =  /*tail*/ llvm_OC_smin_OC_i64((((int64_t)llvm_cbe__unwrap246)), (((int64_t)llvm_cbe__unwrap249)));
  llvm_cbe__unwrap251 = llvm_add_u64(_520, -1);
  goto llvm_cbe_mergeinvert31__2e_loopexit1;

llvm_cbe_mergeinvert31__2e_loopexit1:
  llvm_cbe_iv27_27_ac = llvm_cbe__unwrap251;
  goto llvm_cbe_invert31;

llvm_cbe_invert32:
  llvm_cbe__unwrap253 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  llvm_cbe__unwrap256 = *(double*)(((&((uint8_t*)_174)[((int64_t)40)])));
  _521 =  /*tail*/ llvm_OC_smin_OC_i64((((int64_t)llvm_cbe__unwrap253)), (((int64_t)llvm_cbe__unwrap256)));
  if ((((int64_t)_521) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert_2e_loopexit1;
  } else {
    goto llvm_cbe_invert30;
  }

llvm_cbe_invert33:
  _522 = llvm_cbe__27_de259;
  llvm_cbe__27_de259 = 0;
  _523 = llvm_cbe__27_de260;
  llvm_cbe__27_de260 = (_523 + (_522 * -0.5));
  _524 = llvm_cbe__27_de260;
  llvm_cbe__27_de260 = 0;
  llvm_cbe__unwrap262 = *(double*)_172;
  llvm_cbe__unwrap264 = *(double*)(((&((uint8_t*)_174)[((int64_t)64)])));
  llvm_cbe__unwrap267 = *(double*)(((&((uint8_t*)_174)[((int64_t)72)])));
  llvm_cbe__unwrap268 = (llvm_cbe__unwrap262 - llvm_cbe__unwrap264) / llvm_cbe__unwrap267;
  _525 = llvm_cbe__27_de269;
  llvm_cbe__27_de269 = (_525 + (_524 * llvm_cbe__unwrap268));
  _526 = llvm_cbe__27_de269;
  llvm_cbe__27_de269 = (_526 + (_524 * llvm_cbe__unwrap268));
  _527 = llvm_cbe__27_de270;
  llvm_cbe__27_de270 = (_527 + _524);
  _528 = llvm_cbe__27_de270;
  llvm_cbe__27_de270 = 0;
  _529 = llvm_cbe__cache272;
  _530 = llvm_cbe__27_de273;
  llvm_cbe__27_de273 = (_530 + (_528 * _529));
  _531 = llvm_cbe__27_de273;
  llvm_cbe__27_de273 = (_531 + (_528 * _529));
  _532 = llvm_cbe__27_de273;
  llvm_cbe__27_de273 = 0;
  llvm_cbe__unwrap279 = *(double*)(((&((uint8_t*)_174)[((int64_t)80)])));
  _533 = llvm_cbe__27_de280;
  llvm_cbe__27_de280 = (_533 + (_532 / llvm_cbe__unwrap279));
  _534 = llvm_cbe__27_de280;
  llvm_cbe__27_de280 = 0;
  _535 = llvm_cbe__27_de76;
  llvm_cbe__27_de76 = (_535 + _534);
  _536 = llvm_cbe__27_de269;
  llvm_cbe__27_de269 = 0;
  _537 = llvm_cbe__27_de281;
  llvm_cbe__27_de281 = (_537 + (_536 / llvm_cbe__unwrap267));
  _538 = llvm_cbe__27_de281;
  llvm_cbe__27_de281 = 0;
  _539 = llvm_cbe__27_de44;
  llvm_cbe__27_de44 = (_539 + _538);
  _540 = llvm_cbe__cache282;
  if (_540) {
    goto llvm_cbe_invert32;
  } else {
    goto llvm_cbe_invert30;
  }

llvm_cbe_invert34:
  goto llvm_cbe_invert33;

llvm_cbe_invert_2e_loopexit:
  llvm_cbe__unwrap284 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  llvm_cbe__unwrap286 = llvm_add_u64((((int64_t)llvm_cbe__unwrap284)), -1);
  goto llvm_cbe_mergeinvert36__2e_loopexit;

llvm_cbe_mergeinvert36__2e_loopexit:
  llvm_cbe_iv29_27_ac = llvm_cbe__unwrap286;
  goto llvm_cbe_invert39;

llvm_cbe_invert35:
  _541 = llvm_cbe__27_de288;
  llvm_cbe__27_de288 = 0;
  llvm_cbe__unwrap292 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  _542 = llvm_select_f64((((int64_t)(((int64_t)llvm_cbe__unwrap292))) > ((int64_t)UINT64_C(0))), _541, 0);
  _543 = llvm_cbe__27_de289;
  llvm_cbe__27_de289 = (llvm_select_f64((((int64_t)(((int64_t)llvm_cbe__unwrap292))) > ((int64_t)UINT64_C(0))), (_543 + _541), _543));
  _544 = llvm_select_f64(((((int64_t)(((int64_t)llvm_cbe__unwrap292))) > ((int64_t)UINT64_C(0))) ^ 1), _541, 0);
  _545 = llvm_cbe__27_de259;
  llvm_cbe__27_de259 = (llvm_select_f64((((int64_t)(((int64_t)llvm_cbe__unwrap292))) > ((int64_t)UINT64_C(0))), _545, (_545 + _541)));
  if ((((int64_t)(((int64_t)llvm_cbe__unwrap292))) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert_2e_loopexit;
  } else {
    goto llvm_cbe_invert33;
  }

  do {     /* Syntactic loop 'invert39' to make GCC happy */
llvm_cbe_invert39:
  _571 = llvm_cbe__27_de289;
  llvm_cbe__27_de289 = 0;
  _572 = llvm_cbe_iv29_27_ac;
  llvm_cbe__unwrap352 = *(double*)(((&((uint8_t*)_174)[((int64_t)88)])));
  _573 = llvm_cbe__27_de353;
  llvm_cbe__27_de353 = (_573 + (_571 * llvm_cbe__unwrap352));
  _574 = llvm_cbe__27_de315;
  llvm_cbe__27_de315 = (_574 + _571);
  _575 = llvm_cbe__27_de353;
  llvm_cbe__27_de353 = 0;
  _576 = llvm_cbe_iv29_27_ac;
  llvm_cbe__unwrap358 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  llvm_cbe__unwrap362 = *(double*)(((&((double*)(((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap358)))]))))[((int64_t)_576)])));
  _577 = llvm_select_f64(((llvm_fcmp_oeq(llvm_cbe__unwrap362, 0)) ^ 1), _575, 0);
  _578 = llvm_cbe__27_de320;
  llvm_cbe__27_de320 = (llvm_select_f64((llvm_fcmp_oeq(llvm_cbe__unwrap362, 0)), _578, (_578 + _575)));
  _579 = llvm_select_f64((llvm_fcmp_oeq(llvm_cbe__unwrap362, 0)), _575, 0);
  _580 = llvm_cbe__27_de318;
  llvm_cbe__27_de318 = (llvm_select_f64((llvm_fcmp_oeq(llvm_cbe__unwrap362, 0)), (_580 + _575), _580));
  if ((llvm_fcmp_oeq(llvm_cbe__unwrap362, 0))) {
    goto llvm_cbe_invert37;
  } else {
    goto llvm_cbe_invert38;
  }

llvm_cbe_invert38:
  _559 = llvm_cbe__27_de320;
  llvm_cbe__27_de320 = 0;
  _560 = llvm_cbe__27_de321;
  llvm_cbe__27_de321 = (_560 + _559);
  _561 = llvm_cbe__27_de321;
  llvm_cbe__27_de321 = 0;
  _562 = llvm_cbe_iv29_27_ac;
  llvm_cbe__unwrap327 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  llvm_cbe__unwrap329 = ((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap327)))]));
  llvm_cbe__unwrap331 = *(double*)(((&((double*)llvm_cbe__unwrap329)[((int64_t)_562)])));
  _563 = llvm_cbe__27_de332;
  llvm_cbe__27_de332 = (_563 + (_561 * llvm_cbe__unwrap331));
  _564 = llvm_cbe__27_de333;
  llvm_cbe__27_de333 = (_564 + _561);
  _565 = llvm_cbe__27_de333;
  llvm_cbe__27_de333 = 0;
  _566 = llvm_cbe__27_de295;
  llvm_cbe__27_de295 = (_566 + (-(_565)));
  _567 = llvm_cbe__27_de332;
  llvm_cbe__27_de332 = 0;
  _568 = llvm_cbe_iv29_27_ac;
  _569 = llvm_cbe__cache78;
  llvm_cbe__unwrap337 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap342 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  llvm_cbe__unwrap346 = *(double*)(((&((double*)(((&((double*)llvm_cbe__unwrap329)[((int64_t)(((int64_t)llvm_cbe__unwrap342)))]))))[((int64_t)_568)])));
  llvm_cbe__unwrap349 = *(double*)(((&((double*)(((&((uint8_t*)(((&((double*)_569)[((int64_t)(((int64_t)llvm_cbe__unwrap337)))]))))[((int64_t)-8)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap346)))])));
  _570 = llvm_cbe__27_de295;
  llvm_cbe__27_de295 = (_570 + (_567 / llvm_cbe__unwrap349));
  goto llvm_cbe_invert36;

llvm_cbe_invert37:
  _557 = llvm_cbe__27_de318;
  llvm_cbe__27_de318 = 0;
  _558 = llvm_cbe__27_de295;
  llvm_cbe__27_de295 = (_558 + (-(_557)));
  goto llvm_cbe_invert36;

llvm_cbe_invert36:
  _546 = llvm_cbe__27_de295;
  llvm_cbe__27_de295 = 0;
  _547 = llvm_cbe_iv29_27_ac;
  _548 = llvm_cbe__27_mi_cache;
  llvm_cbe__unwrap300 = *(double*)(((&((uint8_t*)_174)[((int64_t)16)])));
  llvm_cbe__unwrap304 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  llvm_cbe__unwrap308 = *(double*)(((&((uint8_t*)_174)[((int64_t)32)])));
  llvm_cbe__unwrap312 = *(double*)(((&((double*)(((&((double*)(((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap304)))]))))[((int64_t)(((int64_t)llvm_cbe__unwrap308)))]))))[((int64_t)_547)])));
  llvm_cbe__27_ipg298_unwrap = ((&((double*)(((&((uint8_t*)(((&((double*)_548)[((int64_t)(((int64_t)llvm_cbe__unwrap300)))]))))[((int64_t)-8)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap312)))]));
  _549 = *(double*)llvm_cbe__27_ipg298_unwrap;
  *(double*)llvm_cbe__27_ipg298_unwrap = (_549 + _546);
  _550 = llvm_cbe__27_de315;
  llvm_cbe__27_de315 = 0;
  _551 = llvm_cbe_iv29_27_ac;
  _552 = llvm_select_f64(((_551 == UINT64_C(0)) ^ 1), _550, 0);
  _553 = llvm_cbe__27_de289;
  llvm_cbe__27_de289 = (llvm_select_f64((_551 == UINT64_C(0)), _553, (_553 + _550)));
  _554 = llvm_select_f64((_551 == UINT64_C(0)), _550, 0);
  _555 = llvm_cbe__27_de259;
  llvm_cbe__27_de259 = (llvm_select_f64((_551 == UINT64_C(0)), (_555 + _550), _555));
  if ((_551 == UINT64_C(0))) {
    goto llvm_cbe_invert34;
  } else {
    goto llvm_cbe_incinvert36;
  }

llvm_cbe_incinvert36:
  _556 = llvm_cbe_iv29_27_ac;
  llvm_cbe_iv29_27_ac = (llvm_add_u64(_556, -1));
  goto llvm_cbe_invert39;

  } while (1); /* end of syntactic loop 'invert39' */
llvm_cbe_invert_2e_loopexit9:
  llvm_cbe__unwrap370 = *(double*)(((&((uint8_t*)_174)[((int64_t)24)])));
  _581 = llvm_cbe_loopLimit_cache373;
  llvm_cbe__unwrap375 = *(double*)(((&((double*)(((&((double*)(((&((uint8_t*)_174)[((int64_t)96)]))))[((int64_t)(((int64_t)llvm_cbe__unwrap370)))]))))[((int64_t)_581)])));
  if ((llvm_fcmp_olt(llvm_cbe__unwrap375, 0))) {
    goto llvm_cbe_mergeinvert14__2e_loopexit9364;
  } else {
    goto llvm_cbe_mergeinvert14__2e_loopexit9;
  }

llvm_cbe_mergeinvert14__2e_loopexit9364:
  llvm_cbe_iv13_27_ac = 0;
  goto llvm_cbe_invert14;

llvm_cbe_mergeinvert14__2e_loopexit9:
  llvm_cbe_iv13_27_ac = 0;
  goto llvm_cbe_invert15;

llvm_cbe_invert_2e_loopexit12:
  goto llvm_cbe_mergeinvert8__2e_loopexit12;

llvm_cbe_mergeinvert8__2e_loopexit12:
  llvm_cbe_iv_27_ac = 0;
  goto llvm_cbe_invert8;

llvm_cbe_invert40:
  llvm_cbe__27_de = llvm_cbe_differeturn;
  _582 = llvm_cbe__27_de;
  llvm_cbe__27_de = 0;
  _583 = llvm_cbe__cache378;
  _584 = llvm_select_f64((_583 ^ 1), _582, 0);
  _585 = llvm_cbe__27_de288;
  llvm_cbe__27_de288 = (llvm_select_f64(_583, _585, (_585 + _582)));
  _586 = llvm_cbe__cache379;
  switch (_586) {
  default:
    goto llvm_cbe_invert3;
  case ((uint8_t)0):
    goto llvm_cbe_invert4;
  case ((uint8_t)1):
    goto llvm_cbe_invert5;
  case ((uint8_t)2):
    goto llvm_cbe_invert6;
  case ((uint8_t)3):
    goto llvm_cbe_invert7;
  case ((uint8_t)4):
    goto llvm_cbe_invert10;
  case ((uint8_t)5):
    goto llvm_cbe_invert35;
  case ((uint8_t)6):
    goto llvm_cbe_invert_2e_loopexit9;
  case ((uint8_t)7):
    goto llvm_cbe_invert_2e_loopexit12;
  case ((uint8_t)8):
    goto llvm_cbe_invert;
  case ((uint8_t)9):
    goto llvm_cbe_invert1;
  case ((uint8_t)10):
    goto llvm_cbe_invert2;
  }

}


static inline void* __enzyme_exponentialallocation(void* llvm_cbe_ptr, uint64_t llvm_cbe_size, uint64_t llvm_cbe_tsize) {
  uint64_t _627;
  uint64_t _628;
  uint64_t _629;
  uint64_t _630;
  void* _631;
  void* _632;
  void* _632__PHI_TEMPORARY;

  _627 = llvm_OC_ctpop_OC_i64(llvm_cbe_size);
  if (((((uint64_t)_627) < ((uint64_t)UINT64_C(3))) & ((llvm_cbe_size & 1) != UINT64_C(0)))) {
    goto llvm_cbe_grow;
  } else {
    _632__PHI_TEMPORARY = llvm_cbe_ptr;   /* for PHI node */
    goto llvm_cbe_ok;
  }

llvm_cbe_grow:
  _628 = llvm_OC_ctlz_OC_i64(llvm_cbe_size, 1);
  _629 = llvm_cbe_tsize << (llvm_sub_u64(64, _628));
  _630 = llvm_select_u64((llvm_cbe_size == UINT64_C(1)), 0, (llvm_lshr_u64(_629, 1)));
  _631 = realloc(llvm_cbe_ptr, _629);
  _632__PHI_TEMPORARY = _631;   /* for PHI node */
  goto llvm_cbe_ok;

llvm_cbe_ok:
  _632 = _632__PHI_TEMPORARY;
  return _632;
}

