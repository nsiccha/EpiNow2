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

static __forceinline int llvm_fcmp_olt(double X, double Y) { return X <  Y; }
static __forceinline int llvm_fcmp_une(double X, double Y) { return X != Y; }


/* Global Declarations */
/* Helper union for bitcasts */
typedef union {
  uint32_t Int32;
  uint64_t Int64;
  float Float;
  double Double;
} llvmBitCastUnion;

/* Types Declarations */

/* Function definitions */

/* Types Definitions */

/* Function Declarations */
uint32_t gamma_core(void* _1, uint64_t _2, void* _3) __ATTRIBUTELIST__((nothrow));
double gamma_density(void* _16, uint64_t _17) __ATTRIBUTELIST__((nothrow));
void gamma_gradient(void* _28, uint64_t _29, void* _30) __ATTRIBUTELIST__((nothrow));
double tgamma(double _41) __ATTRIBUTELIST__((nothrow));
double lgamma(double _42) __ATTRIBUTELIST__((nothrow));
double digamma(double _43) __ATTRIBUTELIST__((nothrow));
void* memset(void* _44, uint32_t _45, uint64_t _46);


/* LLVM Intrinsic Builtin Function Bodies */
static __forceinline double llvm_OC_floor_OC_f64(double a) {
  double r;
  r = floor(a);
  return r;
}


/* Function Bodies */

uint32_t gamma_core(void* _1, uint64_t _2, void* _3) {
  double _4;
  double _5;
  double _6;
  llvmBitCastUnion _7__BITCAST_TEMPORARY;
  double _8;
  uint32_t _9;
  uint32_t _9__PHI_TEMPORARY;

  if (((((int64_t)_2) < ((int64_t)UINT64_C(0))) | (_3 == ((void*)/*NULL*/0)))) {
    _9__PHI_TEMPORARY = 1;   /* for PHI node */
    goto _10;
  } else {
    goto _11;
  }

_11:
  if ((_2 == UINT64_C(0))) {
    _9__PHI_TEMPORARY = 3;   /* for PHI node */
    goto _10;
  } else {
    goto _12;
  }

_12:
  if ((_1 == ((void*)/*NULL*/0))) {
    _9__PHI_TEMPORARY = 1;   /* for PHI node */
    goto _10;
  } else {
    goto _13;
  }

_13:
  _4 = *(double*)_1;
  _5 =  /*tail*/ llvm_OC_floor_OC_f64(_4);
  if (((llvm_fcmp_olt(_4, 0)) & (llvm_fcmp_une(_5, _4)))) {
    goto _14;
  } else {
    goto _15;
  }

_14:
  _6 =  /*tail*/ tgamma(_4);
  if ((((int64_t)((_7__BITCAST_TEMPORARY.Double = _6, _7__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))) {
    _9__PHI_TEMPORARY = 4;   /* for PHI node */
    goto _10;
  } else {
    goto _15;
  }

_15:
  _8 =  /*tail*/ lgamma(_4);
  *(double*)_3 = _8;
  _9__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _10;

_10:
  _9 = _9__PHI_TEMPORARY;
  return _9;
}

static const ConstantDoubleTy FPConstant1 = 0x7FF8000000000000ULL;    /* nan */

double gamma_density(void* _16, uint64_t _17) {
  double _18;
  double _19;
  double _20;
  llvmBitCastUnion _21__BITCAST_TEMPORARY;
  double _22;
  double _23;
  double _23__PHI_TEMPORARY;

  if (((_16 == ((void*)/*NULL*/0)) | (((int64_t)_17) < ((int64_t)UINT64_C(1))))) {
    _23__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _24;
  } else {
    goto _25;
  }

_25:
  _18 = *(double*)_16;
  _19 =  /*tail*/ llvm_OC_floor_OC_f64(_18);
  if (((llvm_fcmp_olt(_18, 0)) & (llvm_fcmp_une(_19, _18)))) {
    goto _26;
  } else {
    goto _27;
  }

_26:
  _20 =  /*tail*/ tgamma(_18);
  if ((((int64_t)((_21__BITCAST_TEMPORARY.Double = _20, _21__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))) {
    _23__PHI_TEMPORARY = (*(double*)&FPConstant1);   /* for PHI node */
    goto _24;
  } else {
    goto _27;
  }

_27:
  _22 =  /*tail*/ lgamma(_18);
  _23__PHI_TEMPORARY = _22;   /* for PHI node */
  goto _24;

_24:
  _23 = _23__PHI_TEMPORARY;
  return _23;
}


void gamma_gradient(void* _28, uint64_t _29, void* _30) {
  void* _31;
  double _32;
  double _33;
  double _34;
  llvmBitCastUnion _35__BITCAST_TEMPORARY;
  double llvm_cbe__27_de5_2e_0_2e_i;
  double llvm_cbe__27_de5_2e_0_2e_i__PHI_TEMPORARY;
  double _36;
  double _37;

  if ((((int64_t)_29) > ((int64_t)UINT64_C(0)))) {
    goto _38;
  } else {
    goto llvm_cbe_diffegamma_density_2e_exit;
  }

_38:
  _31 = memset(_30, 0, (_29 << 3));
  if ((_28 == ((void*)/*NULL*/0))) {
    goto llvm_cbe_diffegamma_density_2e_exit;
  } else {
    goto _39;
  }

_39:
  _32 = *(double*)_28;
  _33 =  /*tail*/ llvm_OC_floor_OC_f64(_32);
  if (((llvm_fcmp_olt(_32, 0)) & (llvm_fcmp_une(_33, _32)))) {
    goto _40;
  } else {
    goto llvm_cbe_invert3_2e_i;
  }

_40:
  _34 =  /*tail*/ tgamma(_32);
  if ((((int64_t)((_35__BITCAST_TEMPORARY.Double = _34, _35__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__27_de5_2e_0_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert1_2e_i;
  } else {
    goto llvm_cbe_invert3_2e_i;
  }

llvm_cbe_invert1_2e_i:
  llvm_cbe__27_de5_2e_0_2e_i = llvm_cbe__27_de5_2e_0_2e_i__PHI_TEMPORARY;
  if ((_28 == _30)) {
    goto llvm_cbe_diffegamma_density_2e_exit;
  } else {
    goto llvm_cbe_invert1_active_2e_i;
  }

llvm_cbe_invert1_active_2e_i:
  _36 = *(double*)_30;
  *(double*)_30 = (_36 + llvm_cbe__27_de5_2e_0_2e_i);
  goto llvm_cbe_diffegamma_density_2e_exit;

llvm_cbe_invert3_2e_i:
  _37 =  /*tail*/ digamma(_32);
  llvm_cbe__27_de5_2e_0_2e_i__PHI_TEMPORARY = _37;   /* for PHI node */
  goto llvm_cbe_invert1_2e_i;

llvm_cbe_diffegamma_density_2e_exit:
  return;
}

