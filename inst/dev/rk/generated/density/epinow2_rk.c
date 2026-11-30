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

#ifdef _MSC_VER
#define __UNALIGNED_LOAD__(type, align, op) *((type __unaligned*)op)
#else
#define __UNALIGNED_LOAD__(type, align, op) ((struct { type data __attribute__((packed, aligned(align))); }*)op)->data
#endif

#ifdef _MSC_VER
#define __PREFIXALIGN__(X) __declspec(align(X))
#define __POSTFIXALIGN__(X)
#else
#define __PREFIXALIGN__(X)
#define __POSTFIXALIGN__(X) __attribute__((aligned(X)))
#endif

#ifdef _MSC_VER
#define __FUNCTIONALIGN__(X) /* WARNING: THIS FEATURE IS NOT SUPPORTED BY MSVC! */ 
#else
#define __FUNCTIONALIGN__(X) __attribute__((aligned(X)))
#endif

static __forceinline int llvm_fcmp_uno(double X, double Y) { return X != X || Y != Y; }
static __forceinline int llvm_fcmp_olt(double X, double Y) { return X <  Y; }
static __forceinline int llvm_fcmp_oeq(double X, double Y) { return X == Y; }
static __forceinline int llvm_fcmp_une(double X, double Y) { return X != Y; }
static __forceinline int llvm_fcmp_ugt(double X, double Y) { return X >  Y || llvm_fcmp_uno(X, Y); }
static __forceinline int llvm_fcmp_ogt(double X, double Y) { return X >  Y; }


/* Global Declarations */
/* Helper union for bitcasts */
typedef union {
  uint32_t Int32;
  uint64_t Int64;
  float Float;
  double Double;
} llvmBitCastUnion;

/* Types Declarations */
struct l_struct_struct_OC_rk_cpp_KD__KD_view;
struct l_struct_struct_OC_rk_cpp_KD__KD_view_OC_0;
struct l_struct_class_OC_anon_OC_1;
struct l_struct_struct_OC_rk_cpp_KD__KD_array;
struct l_struct_class_OC_anon_OC_2;
struct l_struct_class_OC_anon_OC_3;
struct l_struct_class_OC_anon_OC_4;
struct l_struct_struct_OC_rk_cpp_KD__KD_range;
struct l_struct_class_OC_anon_OC_7;
struct l_struct_class_OC_anon_OC_8;
struct l_struct_class_OC_anon_OC_9;
struct l_struct_class_OC_anon_OC_18;
struct l_struct_struct_OC_rk_cpp_KD__KD_context;
struct l_unnamed_1;
struct l_unnamed_3;
struct l_unnamed_2;
struct l_unnamed_19;
struct l_unnamed_5;
struct l_unnamed_4;
struct l_unnamed_20;
struct l_unnamed_7;
struct l_unnamed_6;
struct l_unnamed_21;
struct l_unnamed_9;
struct l_unnamed_8;
struct l_unnamed_11;
struct l_unnamed_10;
struct l_unnamed_13;
struct l_unnamed_12;
struct l_unnamed_15;
struct l_unnamed_14;
struct l_unnamed_17;
struct l_unnamed_16;
struct l_unnamed_18;
struct l_vector_2_double;

/* Function definitions */

/* Types Definitions */
struct l_struct_struct_OC_rk_cpp_KD__KD_view {
  void* field0;
  uint64_t field1;
};
struct l_struct_struct_OC_rk_cpp_KD__KD_view_OC_0 {
  void* field0;
  uint64_t field1;
};
struct l_struct_class_OC_anon_OC_1 {
  void* field0;
  void* field1;
};
struct l_struct_struct_OC_rk_cpp_KD__KD_array {
  void* field0;
  uint64_t field1;
};
struct l_struct_class_OC_anon_OC_2 {
  void* field0;
  void* field1;
};
struct l_struct_class_OC_anon_OC_3 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
};
struct l_struct_class_OC_anon_OC_4 {
  void* field0;
  void* field1;
  void* field2;
};
struct l_struct_struct_OC_rk_cpp_KD__KD_range {
  uint64_t field0;
  uint64_t field1;
};
struct l_struct_class_OC_anon_OC_7 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
};
struct l_struct_class_OC_anon_OC_8 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
  void* field5;
  void* field6;
  void* field7;
};
struct l_struct_class_OC_anon_OC_9 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
};
struct l_struct_class_OC_anon_OC_18 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
};
struct l_struct_struct_OC_rk_cpp_KD__KD_context {
  uint32_t field0;
  void* field1;
};
struct l_unnamed_1 {
  void* field0;
  uint64_t field1;
};
struct l_unnamed_3 {
  void* field0;
  llvm_cbe_bool field1;
  llvm_cbe_bool field2;
  void* field3;
  double field4;
};
struct l_unnamed_2 {
  struct l_unnamed_3 field0;
  double field1;
};
struct l_unnamed_19 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  llvm_cbe_bool field4;
};
struct l_unnamed_5 {
  void* field0;
  void* field1;
  void* field2;
  struct l_unnamed_19 field3;
  struct l_unnamed_1 field4;
  struct l_unnamed_1 field5;
  void* field6;
  void* field7;
  llvm_cbe_bool field8;
  uint64_t field9;
  void* field10;
  double field11;
  llvm_cbe_bool field12;
  uint64_t field13;
  void* field14;
  void* field15;
  void* field16;
};
struct l_unnamed_4 {
  struct l_unnamed_5 field0;
  struct l_unnamed_1 field1;
  struct l_unnamed_1 field2;
};
struct l_unnamed_20 {
  double field0;
  void* field1;
  void* field2;
};
struct l_unnamed_7 {
  void* field0;
  void* field1;
  void* field2;
  struct l_unnamed_20 field3;
  void* field4;
  llvm_cbe_bool field5;
  double field6;
  double field7;
  uint64_t field8;
  uint64_t field9;
  void* field10;
  double field11;
  llvm_cbe_bool field12;
  uint64_t field13;
  void* field14;
  void* field15;
  void* field16;
  void* field17;
  void* field18;
  void* field19;
};
struct l_unnamed_6 {
  struct l_unnamed_7 field0;
  double field1;
};
struct l_unnamed_21 {
  llvm_cbe_bool field0;
  double field1;
  double field2;
  llvm_cbe_bool field3;
};
struct l_unnamed_9 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  uint64_t field4;
  struct l_unnamed_21 field5;
  void* field6;
  llvm_cbe_bool field7;
  uint64_t field8;
};
struct l_unnamed_8 {
  struct l_unnamed_9 field0;
  double field1;
};
struct l_unnamed_11 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
  llvm_cbe_bool field5;
  llvm_cbe_bool field6;
  void* field7;
  double field8;
  double field9;
  llvm_cbe_bool field10;
};
struct l_unnamed_10 {
  struct l_unnamed_11 field0;
  struct l_unnamed_1 field1;
  struct l_unnamed_1 field2;
};
struct l_unnamed_13 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
  void* field5;
  llvm_cbe_bool field6;
  uint64_t field7;
  uint64_t field8;
  uint64_t field9;
  void* field10;
  uint64_t field11;
  void* field12;
  void* field13;
  void* field14;
  void* field15;
  void* field16;
  void* field17;
  void* field18;
  void* field19;
  void* field20;
  void* field21;
};
struct l_unnamed_12 {
  struct l_unnamed_13 field0;
  struct l_unnamed_1 field1;
  struct l_unnamed_1 field2;
};
struct l_unnamed_15 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
  llvm_cbe_bool field5;
  uint64_t field6;
  uint64_t field7;
  uint64_t field8;
  void* field9;
};
struct l_unnamed_14 {
  struct l_unnamed_15 field0;
  struct l_unnamed_1 field1;
  struct l_unnamed_1 field2;
};
struct l_unnamed_17 {
  void* field0;
  void* field1;
  void* field2;
  void* field3;
  void* field4;
  void* field5;
  void* field6;
  void* field7;
  void* field8;
  void* field9;
  void* field10;
  void* field11;
  void* field12;
  void* field13;
  llvm_cbe_bool field14;
  void* field15;
  double field16;
  uint64_t field17;
  void* field18;
  void* field19;
  void* field20;
  void* field21;
  void* field22;
  void* field23;
  void* field24;
  void* field25;
  void* field26;
  void* field27;
};
struct l_unnamed_16 {
  struct l_unnamed_17 field0;
  struct l_unnamed_1 field1;
  struct l_unnamed_1 field2;
};
struct l_unnamed_18 {
  llvm_cbe_bool field0;
  double field1;
  llvm_cbe_bool field2;
  double field3;
  llvm_cbe_bool field4;
};
struct l_vector_2_double {
  double vector[2];
} __POSTFIXALIGN__(16);

/* Function Declarations */
uint32_t rk_epinow2_status_raw(void* _1, uint64_t _2, void* _3, uint64_t _4, void* _5, uint64_t _6, void* _7, uint64_t _8, uint64_t _9, uint64_t _10, double _11, double _12, double _13, uint64_t _14, double _15, uint64_t _16, double _17, void* _18) __ATTRIBUTELIST__((nothrow));
double rk_epinow2_density_raw(void* _135, uint64_t _136, void* _137, uint64_t _138, void* _139, uint64_t _140, void* _141, uint64_t _142, uint64_t _143, uint64_t _144, double _145, double _146, double _147, uint64_t _148, double _149, uint64_t _150, double _151) __ATTRIBUTELIST__((nothrow));
void rk_epinow2_gradient_raw(void* _155, uint64_t _156, void* _157, uint64_t _158, void* _159, uint64_t _160, void* _161, uint64_t _162, uint64_t _163, uint64_t _164, double _165, double _166, double _167, uint64_t _168, double _169, uint64_t _170, double _171, void* _172) __ATTRIBUTELIST__((nothrow));
static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv(void* _567) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv(void* _580) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv(void* _609) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv(void* _661) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv(void* _687) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv(void* _723) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv(void* _820) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv(void* _852) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
double exp(double _1422) __ATTRIBUTELIST__((nothrow));
void* malloc(uint64_t _1423) __ATTRIBUTELIST__((nothrow, alloc_size(1)));
void free(void* _1424) __ATTRIBUTELIST__((nothrow));
uint32_t __gxx_personality_v0(int vararg_dummy_arg, ...);
double log(double _1425) __ATTRIBUTELIST__((nothrow));
double tgamma(double _1426) __ATTRIBUTELIST__((nothrow));
double lgamma(double _1427) __ATTRIBUTELIST__((nothrow));
void* calloc(uint64_t _1428, uint64_t _1429) __ATTRIBUTELIST__((nothrow, alloc_size(1,2)));
static struct l_unnamed_2 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv(void* _906, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
void* realloc(void* _1430, uint64_t _1431) __ATTRIBUTELIST__((nothrow, alloc_size(2)));
static struct l_unnamed_4 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv(void* _919, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_6 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv(void* _981, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_8 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv(void* _1088, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_10 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv(void* _1117, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_12 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv(void* _1145, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_14 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv(void* _1276, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
static struct l_unnamed_16 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv(void* _1310, void* llvm_cbe__27_) __ATTRIBUTELIST__((nothrow)) __FUNCTIONALIGN__(2) ;
void* memset(void* _1432, uint32_t _1433, uint64_t _1434);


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
static __forceinline uint8_t llvm_select_u8(llvm_cbe_bool condition, uint8_t iftrue, uint8_t ifnot) {
  uint8_t r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline uint32_t llvm_select_u32(llvm_cbe_bool condition, uint32_t iftrue, uint32_t ifnot) {
  uint32_t r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline uint64_t llvm_select_u64(llvm_cbe_bool condition, uint64_t iftrue, uint64_t ifnot) {
  uint64_t r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline void* llvm_select_ptr(llvm_cbe_bool condition, void* iftrue, void* ifnot) {
  void* r;
  r = condition ? iftrue : ifnot;
  return r;
}
static __forceinline uint64_t llvm_add_u64(uint64_t a, uint64_t b) {
  uint64_t r = a + b;
  return r;
}
static __forceinline struct l_vector_2_double llvm_fadd_f64x2(struct l_vector_2_double a, struct l_vector_2_double b) {
  struct l_vector_2_double r;
  r.vector[0] = a.vector[0] + b.vector[0];
  r.vector[1] = a.vector[1] + b.vector[1];
  return r;
}
static __forceinline uint64_t llvm_sub_u64(uint64_t a, uint64_t b) {
  uint64_t r = a - b;
  return r;
}
static __forceinline struct l_vector_2_double llvm_fmul_f64x2(struct l_vector_2_double a, struct l_vector_2_double b) {
  struct l_vector_2_double r;
  r.vector[0] = a.vector[0] * b.vector[0];
  r.vector[1] = a.vector[1] * b.vector[1];
  return r;
}
static __forceinline struct l_unnamed_1 llvm_ctor_unnamed_1(void* x0, uint64_t x1) {
  struct l_unnamed_1 r;
  r.field0 = x0;
  r.field1 = x1;
  return r;
}
static __forceinline struct l_unnamed_3 llvm_ctor_unnamed_3(void* x0, llvm_cbe_bool x1, llvm_cbe_bool x2, void* x3, double x4) {
  struct l_unnamed_3 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  return r;
}
static __forceinline struct l_unnamed_2 llvm_ctor_unnamed_2(struct l_unnamed_3 x0, double x1) {
  struct l_unnamed_2 r;
  r.field0 = x0;
  r.field1 = x1;
  return r;
}
static __forceinline struct l_unnamed_19 llvm_ctor_unnamed_19(void* x0, void* x1, void* x2, void* x3, llvm_cbe_bool x4) {
  struct l_unnamed_19 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  return r;
}
static __forceinline struct l_unnamed_5 llvm_ctor_unnamed_5(void* x0, void* x1, void* x2, struct l_unnamed_19 x3, struct l_unnamed_1 x4, struct l_unnamed_1 x5, void* x6, void* x7, llvm_cbe_bool x8, uint64_t x9, void* x10, double x11, llvm_cbe_bool x12, uint64_t x13, void* x14, void* x15, void* x16) {
  struct l_unnamed_5 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  r.field10 = x10;
  r.field11 = x11;
  r.field12 = x12;
  r.field13 = x13;
  r.field14 = x14;
  r.field15 = x15;
  r.field16 = x16;
  return r;
}
static __forceinline struct l_unnamed_4 llvm_ctor_unnamed_4(struct l_unnamed_5 x0, struct l_unnamed_1 x1, struct l_unnamed_1 x2) {
  struct l_unnamed_4 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_20 llvm_ctor_unnamed_20(double x0, void* x1, void* x2) {
  struct l_unnamed_20 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_7 llvm_ctor_unnamed_7(void* x0, void* x1, void* x2, struct l_unnamed_20 x3, void* x4, llvm_cbe_bool x5, double x6, double x7, uint64_t x8, uint64_t x9, void* x10, double x11, llvm_cbe_bool x12, uint64_t x13, void* x14, void* x15, void* x16, void* x17, void* x18, void* x19) {
  struct l_unnamed_7 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  r.field10 = x10;
  r.field11 = x11;
  r.field12 = x12;
  r.field13 = x13;
  r.field14 = x14;
  r.field15 = x15;
  r.field16 = x16;
  r.field17 = x17;
  r.field18 = x18;
  r.field19 = x19;
  return r;
}
static __forceinline struct l_unnamed_6 llvm_ctor_unnamed_6(struct l_unnamed_7 x0, double x1) {
  struct l_unnamed_6 r;
  r.field0 = x0;
  r.field1 = x1;
  return r;
}
static __forceinline struct l_unnamed_21 llvm_ctor_unnamed_21(llvm_cbe_bool x0, double x1, double x2, llvm_cbe_bool x3) {
  struct l_unnamed_21 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  return r;
}
static __forceinline struct l_unnamed_9 llvm_ctor_unnamed_9(void* x0, void* x1, void* x2, void* x3, uint64_t x4, struct l_unnamed_21 x5, void* x6, llvm_cbe_bool x7, uint64_t x8) {
  struct l_unnamed_9 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  return r;
}
static __forceinline struct l_unnamed_8 llvm_ctor_unnamed_8(struct l_unnamed_9 x0, double x1) {
  struct l_unnamed_8 r;
  r.field0 = x0;
  r.field1 = x1;
  return r;
}
static __forceinline struct l_unnamed_11 llvm_ctor_unnamed_11(void* x0, void* x1, void* x2, void* x3, void* x4, llvm_cbe_bool x5, llvm_cbe_bool x6, void* x7, double x8, double x9, llvm_cbe_bool x10) {
  struct l_unnamed_11 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  r.field10 = x10;
  return r;
}
static __forceinline struct l_unnamed_10 llvm_ctor_unnamed_10(struct l_unnamed_11 x0, struct l_unnamed_1 x1, struct l_unnamed_1 x2) {
  struct l_unnamed_10 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_13 llvm_ctor_unnamed_13(void* x0, void* x1, void* x2, void* x3, void* x4, void* x5, llvm_cbe_bool x6, uint64_t x7, uint64_t x8, uint64_t x9, void* x10, uint64_t x11, void* x12, void* x13, void* x14, void* x15, void* x16, void* x17, void* x18, void* x19, void* x20, void* x21) {
  struct l_unnamed_13 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  r.field10 = x10;
  r.field11 = x11;
  r.field12 = x12;
  r.field13 = x13;
  r.field14 = x14;
  r.field15 = x15;
  r.field16 = x16;
  r.field17 = x17;
  r.field18 = x18;
  r.field19 = x19;
  r.field20 = x20;
  r.field21 = x21;
  return r;
}
static __forceinline struct l_unnamed_12 llvm_ctor_unnamed_12(struct l_unnamed_13 x0, struct l_unnamed_1 x1, struct l_unnamed_1 x2) {
  struct l_unnamed_12 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_15 llvm_ctor_unnamed_15(void* x0, void* x1, void* x2, void* x3, void* x4, llvm_cbe_bool x5, uint64_t x6, uint64_t x7, uint64_t x8, void* x9) {
  struct l_unnamed_15 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  return r;
}
static __forceinline struct l_unnamed_14 llvm_ctor_unnamed_14(struct l_unnamed_15 x0, struct l_unnamed_1 x1, struct l_unnamed_1 x2) {
  struct l_unnamed_14 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_17 llvm_ctor_unnamed_17(void* x0, void* x1, void* x2, void* x3, void* x4, void* x5, void* x6, void* x7, void* x8, void* x9, void* x10, void* x11, void* x12, void* x13, llvm_cbe_bool x14, void* x15, double x16, uint64_t x17, void* x18, void* x19, void* x20, void* x21, void* x22, void* x23, void* x24, void* x25, void* x26, void* x27) {
  struct l_unnamed_17 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  r.field5 = x5;
  r.field6 = x6;
  r.field7 = x7;
  r.field8 = x8;
  r.field9 = x9;
  r.field10 = x10;
  r.field11 = x11;
  r.field12 = x12;
  r.field13 = x13;
  r.field14 = x14;
  r.field15 = x15;
  r.field16 = x16;
  r.field17 = x17;
  r.field18 = x18;
  r.field19 = x19;
  r.field20 = x20;
  r.field21 = x21;
  r.field22 = x22;
  r.field23 = x23;
  r.field24 = x24;
  r.field25 = x25;
  r.field26 = x26;
  r.field27 = x27;
  return r;
}
static __forceinline struct l_unnamed_16 llvm_ctor_unnamed_16(struct l_unnamed_17 x0, struct l_unnamed_1 x1, struct l_unnamed_1 x2) {
  struct l_unnamed_16 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  return r;
}
static __forceinline struct l_unnamed_18 llvm_ctor_unnamed_18(llvm_cbe_bool x0, double x1, llvm_cbe_bool x2, double x3, llvm_cbe_bool x4) {
  struct l_unnamed_18 r;
  r.field0 = x0;
  r.field1 = x1;
  r.field2 = x2;
  r.field3 = x3;
  r.field4 = x4;
  return r;
}
static __forceinline struct l_vector_2_double llvm_ctor_f64x2(double x0, double x1) {
  struct l_vector_2_double r;
  r.vector[0] = x0;
  r.vector[1] = x1;
  return r;
}
static __forceinline double llvm_OC_fabs_OC_f64(double a) {
  double r;
  r = fabs(a);
  return r;
}
static __forceinline double llvm_OC_floor_OC_f64(double a) {
  double r;
  r = floor(a);
  return r;
}
static __forceinline uint64_t llvm_OC_smin_OC_i64(int64_t a, int64_t b) {
  uint64_t r;
  r = a < b ? a : b;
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
static __forceinline uint64_t llvm_OC_smax_OC_i64(int64_t a, int64_t b) {
  uint64_t r;
  r = a > b ? a : b;
  return r;
}
static __forceinline uint64_t llvm_OC_umin_OC_i64(uint64_t a, uint64_t b) {
  uint64_t r;
  r = a < b ? a : b;
  return r;
}


/* Function Bodies */

uint32_t rk_epinow2_status_raw(void* _1, uint64_t _2, void* _3, uint64_t _4, void* _5, uint64_t _6, void* _7, uint64_t _8, uint64_t _9, uint64_t _10, double _11, double _12, double _13, uint64_t _14, double _15, uint64_t _16, double _17, void* _18) {
  struct l_struct_struct_OC_rk_cpp_KD__KD_view _19;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_view_OC_0 _20;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_view_OC_0 _21;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_view _22;    /* Address-exposed local */
  double _23;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_1 _24;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_array _25;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_2 _26;    /* Address-exposed local */
  double _27;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_3 _28;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_4 _29;    /* Address-exposed local */
  double _30;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_range _31;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_array _32;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_7 _33;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_array _34;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_8 _35;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_array _36;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_9 _37;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_18 _38;    /* Address-exposed local */
  uint64_t _39;    /* Address-exposed local */
  uint64_t _40;    /* Address-exposed local */
  uint64_t _41;    /* Address-exposed local */
  double _42;    /* Address-exposed local */
  uint64_t _43;    /* Address-exposed local */
  double _44;    /* Address-exposed local */
  struct l_struct_struct_OC_rk_cpp_KD__KD_context _45;    /* Address-exposed local */
  void* _46;
  void* _47;
  double _48;
  uint32_t _49;
  struct l_unnamed_1 _50;
  uint32_t _51;
  double _52;
  uint32_t _53;
  double _54;
  uint32_t _55;
  struct l_unnamed_1 _56;
  uint32_t _57;
  struct l_unnamed_1 _58;
  uint32_t _59;
  struct l_unnamed_1 _60;
  uint32_t _61;
  uint64_t _62;
  void* _63;
  double _64;
  double _65;
  uint32_t _66;
  double _67;
  double _68;
  uint64_t _69;
  double _70;
  double _71;
  uint32_t _72;
  double _73;
  double _74;
  struct l_unnamed_1 _75;
  uint32_t _76;
  uint64_t _77;
  void* _78;
  void* _79;
  double _80;
  double _80__PHI_TEMPORARY;
  void* _81;
  void* _81__PHI_TEMPORARY;
  double _82;
  double _83;
  void* _84;
  uint32_t _85;
  uint32_t _85__PHI_TEMPORARY;
  uint32_t _86;
  uint32_t _86__PHI_TEMPORARY;
  uint32_t _87;
  uint32_t _87__PHI_TEMPORARY;
  double _88;
  double _88__PHI_TEMPORARY;
  uint32_t _89;
  uint32_t _89__PHI_TEMPORARY;
  void* _90;
  void* _91;
  void* _91__PHI_TEMPORARY;
  void* _92;
  void* _93;
  uint32_t _94;
  uint32_t _95;
  uint32_t _95__PHI_TEMPORARY;
  uint32_t _96;
  uint32_t _96__PHI_TEMPORARY;

  _39 = _9;
  _40 = _10;
  _41 = _14;
  _42 = _15;
  _43 = _16;
  _44 = _17;
  if ((_18 == ((void*)/*NULL*/0))) {
    _96__PHI_TEMPORARY = 1;   /* for PHI node */
    goto _97;
  } else {
    goto _98;
  }

_98:
  _46 = memset((&_45), 0, 16);
  if ((((int64_t)_2) < ((int64_t)UINT64_C(0)))) {
    goto _99;
  } else {
    goto _100;
  }

_100:
  if (((_1 == ((void*)/*NULL*/0)) & (_2 != UINT64_C(0)))) {
    goto _99;
  } else {
    goto _101;
  }

_99:
  *((uint32_t*)&_45) = 1;
  _89__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _102;

_101:
  *((void**)&_19) = _1;
  _47 = ((&((uint8_t*)(&_19))[((int64_t)8)]));
  *(uint64_t*)_47 = _2;
  if ((((int64_t)_4) < ((int64_t)UINT64_C(0)))) {
    goto _103;
  } else {
    goto _104;
  }

_104:
  if (((_3 == ((void*)/*NULL*/0)) & (_4 != UINT64_C(0)))) {
    goto _103;
  } else {
    goto _105;
  }

_103:
  *((uint32_t*)&_45) = 1;
  _89__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _102;

_105:
  *((void**)&_20) = _3;
  *(uint64_t*)(((&((uint8_t*)(&_20))[((int64_t)8)]))) = _4;
  if ((((int64_t)_6) < ((int64_t)UINT64_C(0)))) {
    goto _106;
  } else {
    goto _107;
  }

_107:
  if (((_5 == ((void*)/*NULL*/0)) & (_6 != UINT64_C(0)))) {
    goto _106;
  } else {
    goto _108;
  }

_106:
  *((uint32_t*)&_45) = 1;
  _89__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _102;

_108:
  *((void**)&_21) = _5;
  *(uint64_t*)(((&((uint8_t*)(&_21))[((int64_t)8)]))) = _6;
  if ((((int64_t)_8) < ((int64_t)UINT64_C(0)))) {
    goto _109;
  } else {
    goto _110;
  }

_110:
  if (((_7 == ((void*)/*NULL*/0)) & (_8 != UINT64_C(0)))) {
    goto _109;
  } else {
    goto _111;
  }

_109:
  *((uint32_t*)&_45) = 1;
  _89__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _102;

_111:
  *((void**)&_22) = _7;
  *(uint64_t*)(((&((uint8_t*)(&_22))[((int64_t)8)]))) = _8;
  *((void**)&_24) = (&_45);
  *(void**)(((&((uint8_t*)(&_24))[((int64_t)8)]))) = (&_19);
  _48 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv((&_24));
  _23 = _48;
  _49 = *((uint32_t*)&_45);
  if ((_49 == 0u)) {
    goto _112;
  } else {
    goto _113;
  }

_113:
  _89__PHI_TEMPORARY = _49;   /* for PHI node */
  goto _102;

_112:
  *((void**)&_26) = (&_45);
  *(void**)(((&((uint8_t*)(&_26))[((int64_t)8)]))) = (&_22);
  _50 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv((&_26));
  *((void**)&_25) = ((_50.field0));
  *(uint64_t*)(((&((uint8_t*)(&_25))[((int64_t)8)]))) = ((_50.field1));
  _51 = *((uint32_t*)&_45);
  if ((_51 == 0u)) {
    goto _114;
  } else {
    goto _115;
  }

_115:
  _89__PHI_TEMPORARY = _51;   /* for PHI node */
  goto _102;

_114:
  *((void**)&_28) = (&_45);
  *(void**)(((&((uint8_t*)(&_28))[((int64_t)8)]))) = (&_25);
  *(void**)(((&((uint8_t*)(&_28))[((int64_t)16)]))) = (&_23);
  *(void**)(((&((uint8_t*)(&_28))[((int64_t)24)]))) = (&_42);
  *(void**)(((&((uint8_t*)(&_28))[((int64_t)32)]))) = (&_43);
  _52 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv((&_28));
  _27 = _52;
  _53 = *((uint32_t*)&_45);
  if ((_53 == 0u)) {
    goto _116;
  } else {
    _85__PHI_TEMPORARY = _53;   /* for PHI node */
    goto _117;
  }

_116:
  *((void**)&_29) = (&_45);
  *(void**)(((&((uint8_t*)(&_29))[((int64_t)8)]))) = (&_20);
  *(void**)(((&((uint8_t*)(&_29))[((int64_t)16)]))) = (&_41);
  _54 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv((&_29));
  _55 = *((uint32_t*)&_45);
  if ((_55 == 0u)) {
    goto _118;
  } else {
    _85__PHI_TEMPORARY = _55;   /* for PHI node */
    goto _117;
  }

_118:
  _30 = 0;
  *((uint64_t*)&_31) = 2;
  *(uint64_t*)(((&((uint8_t*)(&_31))[((int64_t)8)]))) = (llvm_add_u64(_10, _9));
  *((void**)&_33) = (&_45);
  *(void**)(((&((uint8_t*)(&_33))[((int64_t)8)]))) = (&_19);
  *(void**)(((&((uint8_t*)(&_33))[((int64_t)16)]))) = (&_27);
  *(void**)(((&((uint8_t*)(&_33))[((int64_t)24)]))) = (&_40);
  _56 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv((&_33));
  *((void**)&_32) = ((_56.field0));
  *(uint64_t*)(((&((uint8_t*)(&_32))[((int64_t)8)]))) = ((_56.field1));
  _57 = *((uint32_t*)&_45);
  if ((_57 == 0u)) {
    goto _119;
  } else {
    goto _120;
  }

_120:
  _89__PHI_TEMPORARY = _57;   /* for PHI node */
  goto _102;

_119:
  *((void**)&_35) = (&_45);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)8)]))) = (&_31);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)16)]))) = (&_30);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)24)]))) = (&_32);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)32)]))) = (&_40);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)40)]))) = (&_27);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)48)]))) = (&_23);
  *(void**)(((&((uint8_t*)(&_35))[((int64_t)56)]))) = (&_25);
  _58 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv((&_35));
  *((void**)&_34) = ((_58.field0));
  *(uint64_t*)(((&((uint8_t*)(&_34))[((int64_t)8)]))) = ((_58.field1));
  _59 = *((uint32_t*)&_45);
  if ((_59 == 0u)) {
    goto _121;
  } else {
    goto _122;
  }

_122:
  _89__PHI_TEMPORARY = _59;   /* for PHI node */
  goto _102;

_121:
  *((void**)&_37) = (&_45);
  *(void**)(((&((uint8_t*)(&_37))[((int64_t)8)]))) = (&_39);
  *(void**)(((&((uint8_t*)(&_37))[((int64_t)16)]))) = (&_34);
  *(void**)(((&((uint8_t*)(&_37))[((int64_t)24)]))) = (&_40);
  _60 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv((&_37));
  *((void**)&_36) = ((_60.field0));
  *(uint64_t*)(((&((uint8_t*)(&_36))[((int64_t)8)]))) = ((_60.field1));
  _61 = *((uint32_t*)&_45);
  if ((_61 == 0u)) {
    goto _123;
  } else {
    _87__PHI_TEMPORARY = _61;   /* for PHI node */
    goto _124;
  }

_123:
  _62 = *(uint64_t*)_47;
  if ((((int64_t)_62) < ((int64_t)UINT64_C(1)))) {
    _86__PHI_TEMPORARY = 3;   /* for PHI node */
    goto _125;
  } else {
    goto _126;
  }

_126:
  _63 = *((void**)&_19);
  _64 = *(double*)_63;
  if ((llvm_fcmp_olt(_12, 0))) {
    _86__PHI_TEMPORARY = 4;   /* for PHI node */
    goto _125;
  } else {
    goto _127;
  }

_127:
  _65 = log(_12);
  _66 = *((uint32_t*)&_45);
  if ((_66 == 0u)) {
    goto _128;
  } else {
    _87__PHI_TEMPORARY = _66;   /* for PHI node */
    goto _124;
  }

_128:
  _67 = (_64 - _11) / (llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_12, 0)), (llvm_fcmp_oeq(_64, _11)), 0)), 1, _12));
  _68 = (-0.91893853320467266 - ((_67 * _67) * 0.5)) - (llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_12, 0)), (llvm_fcmp_une(_64, _11)), 0)), 0, _65));
  _69 = *(uint64_t*)_47;
  if ((((int64_t)_69) < ((int64_t)UINT64_C(2)))) {
    _86__PHI_TEMPORARY = 3;   /* for PHI node */
    goto _125;
  } else {
    goto _129;
  }

_129:
  _70 = *(double*)(((&((uint8_t*)_63)[((int64_t)8)])));
  if ((llvm_fcmp_olt(_13, 0))) {
    _86__PHI_TEMPORARY = 4;   /* for PHI node */
    goto _125;
  } else {
    goto _130;
  }

_130:
  _71 = log(_13);
  _72 = *((uint32_t*)&_45);
  if ((_72 == 0u)) {
    goto _131;
  } else {
    _87__PHI_TEMPORARY = _72;   /* for PHI node */
    goto _124;
  }

_131:
  _73 = (_70 - _54) / (llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_13, 0)), (llvm_fcmp_oeq(_70, _54)), 0)), 1, _13));
  _74 = _68 + ((-0.91893853320467266 - ((_73 * _73) * 0.5)) - (llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_13, 0)), (llvm_fcmp_une(_70, _54)), 0)), 0, _71)));
  *((void**)&_38) = (&_45);
  *(void**)(((&((uint8_t*)(&_38))[((int64_t)8)]))) = (&_20);
  *(void**)(((&((uint8_t*)(&_38))[((int64_t)16)]))) = (&_36);
  *(void**)(((&((uint8_t*)(&_38))[((int64_t)24)]))) = (&_21);
  *(void**)(((&((uint8_t*)(&_38))[((int64_t)32)]))) = (&_44);
  _75 = _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv((&_38));
  _76 = *((uint32_t*)&_45);
  if ((_76 == 0u)) {
    goto _132;
  } else {
    _87__PHI_TEMPORARY = _76;   /* for PHI node */
    goto _124;
  }

_132:
  _77 = (_75.field1);
  _78 = (_75.field0);
  _79 = ((&((uint8_t*)_78)[((int64_t)(_77 << 3))]));
  if ((_77 == UINT64_C(0))) {
    _88__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    _80__PHI_TEMPORARY = 0;   /* for PHI node */
    _81__PHI_TEMPORARY = _78;   /* for PHI node */
    goto llvm_cbe__2e_preheader18;
  }

  do {     /* Syntactic loop '.preheader18' to make GCC happy */
llvm_cbe__2e_preheader18:
  _80 = _80__PHI_TEMPORARY;
  _81 = _81__PHI_TEMPORARY;
  _82 = *(double*)_81;
  _83 = _80 + _82;
  _84 = ((&((uint8_t*)_81)[((int64_t)8)]));
  if ((_84 == _79)) {
    _88__PHI_TEMPORARY = _83;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    _80__PHI_TEMPORARY = _83;   /* for PHI node */
    _81__PHI_TEMPORARY = _84;   /* for PHI node */
    goto llvm_cbe__2e_preheader18;
  }

  } while (1); /* end of syntactic loop '.preheader18' */
_117:
  _85 = _85__PHI_TEMPORARY;
  _89__PHI_TEMPORARY = _85;   /* for PHI node */
  goto _102;

_125:
  _86 = _86__PHI_TEMPORARY;
  *((uint32_t*)&_45) = _86;
  _87__PHI_TEMPORARY = _86;   /* for PHI node */
  goto _124;

_124:
  _87 = _87__PHI_TEMPORARY;
  _89__PHI_TEMPORARY = _87;   /* for PHI node */
  goto _102;

llvm_cbe__2e_loopexit:
  _88 = _88__PHI_TEMPORARY;
  *(double*)_18 = (_74 + _88);
  _89__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _102;

_102:
  _89 = _89__PHI_TEMPORARY;
  _90 = *(void**)(((&((uint8_t*)(&_45))[((int64_t)8)])));
  if ((_90 == ((void*)/*NULL*/0))) {
    _95__PHI_TEMPORARY = _89;   /* for PHI node */
    goto _133;
  } else {
    _91__PHI_TEMPORARY = _90;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  _91 = _91__PHI_TEMPORARY;
  _92 = *(void**)(((&((uint8_t*)_91)[((int64_t)8)])));
  _93 = *(void**)_91;
  free(_93);
  free(_91);
  if ((_92 == ((void*)/*NULL*/0))) {
    goto _134;
  } else {
    _91__PHI_TEMPORARY = _92;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  } while (1); /* end of syntactic loop '.preheader' */
_134:
  _94 = *((uint32_t*)&_45);
  _95__PHI_TEMPORARY = _94;   /* for PHI node */
  goto _133;

_133:
  _95 = _95__PHI_TEMPORARY;
  _96__PHI_TEMPORARY = _95;   /* for PHI node */
  goto _97;

_97:
  _96 = _96__PHI_TEMPORARY;
  return _96;
}

static const ConstantDoubleTy FPConstant1 = 0x7FF8000000000000ULL;    /* nan */

double rk_epinow2_density_raw(void* _135, uint64_t _136, void* _137, uint64_t _138, void* _139, uint64_t _140, void* _141, uint64_t _142, uint64_t _143, uint64_t _144, double _145, double _146, double _147, uint64_t _148, double _149, uint64_t _150, double _151) {
  double _152;    /* Address-exposed local */
  uint32_t _153;
  double _154;

  _152 = 0;
  _153 = rk_epinow2_status_raw(_135, _136, _137, _138, _139, _140, _141, _142, _143, _144, _145, _146, _147, _148, _149, _150, _151, (&_152));
  _154 = _152;
  return (llvm_select_f64((_153 == 0u), _154, (*(double*)&FPConstant1)));
}


void rk_epinow2_gradient_raw(void* _155, uint64_t _156, void* _157, uint64_t _158, void* _159, uint64_t _160, void* _161, uint64_t _162, uint64_t _163, uint64_t _164, double _165, double _166, double _167, uint64_t _168, double _169, uint64_t _170, double _171, void* _172) {
  struct l_struct_class_OC_anon_OC_1 _173;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_18 _174;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_2 _175;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_9 _176;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_3 _177;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_8 _178;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_4 _179;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_7 _180;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_7 llvm_cbe__27_mi50_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_4 llvm_cbe__27_mi47_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_8 llvm_cbe__27_mi46_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_3 llvm_cbe__27_mi45_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_9 llvm_cbe__27_mi42_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_2 llvm_cbe__27_mi41_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_18 llvm_cbe__27_mi40_2e_i_2e_i;    /* Address-exposed local */
  struct l_struct_class_OC_anon_OC_1 llvm_cbe__27_mi38_2e_i_2e_i;    /* Address-exposed local */
  void* _181;
  void* llvm_cbe_calloc_2e_i_2e_i;
  void* _182;
  void* _183;
  void* _184;
  void* llvm_cbe__27_mi49_2e_i_2e_i;
  void* _185;
  void* llvm_cbe_calloc33_2e_i_2e_i;
  void* _186;
  void* _187;
  void* _188;
  void* _189;
  void* llvm_cbe_calloc34_2e_i_2e_i;
  void* _190;
  void* llvm_cbe__27_mi43_2e_i_2e_i;
  void* _191;
  void* _192;
  void* _193;
  void* _194;
  void* llvm_cbe_calloc35_2e_i_2e_i;
  void* _195;
  void* _196;
  void* _197;
  void* _198;
  void* llvm_cbe__27_mi37_2e_i_2e_i;
  void* _199;
  void* _200;
  void* llvm_cbe_calloc36_2e_i_2e_i;
  void* _201;
  void* llvm_cbe__27_mi35_2e_i_2e_i;
  void* _202;
  void* llvm_cbe_calloc37_2e_i_2e_i;
  void* _203;
  void* _204;
  void* llvm_cbe_calloc38_2e_i_2e_i;
  void* _205;
  void* llvm_cbe__27_mi32_2e_i_2e_i;
  void* _206;
  void* llvm_cbe_calloc39_2e_i_2e_i;
  void* _207;
  void* llvm_cbe_calloc40_2e_i_2e_i;
  void* llvm_cbe_calloc41_2e_i_2e_i;
  void* _208;
  struct l_unnamed_2 llvm_cbe__augmented_2e_i_2e_i;
  struct l_unnamed_3 llvm_cbe_subcache_2e_i_2e_i;
  void* llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  uint32_t _209;
  struct l_unnamed_4 llvm_cbe__augmented56_2e_i_2e_i;
  struct l_unnamed_5 llvm_cbe_subcache57_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;
  struct l_unnamed_1 _210;
  uint64_t _211;
  uint32_t _212;
  struct l_unnamed_6 llvm_cbe__augmented59_2e_i_2e_i;
  struct l_unnamed_7 llvm_cbe_subcache60_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;
  uint32_t _213;
  struct l_unnamed_8 llvm_cbe__augmented65_2e_i_2e_i;
  struct l_unnamed_9 llvm_cbe_subcache66_2e_i_2e_i;
  void* llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  double _214;
  uint32_t _215;
  struct l_unnamed_10 llvm_cbe__augmented71_2e_i_2e_i;
  struct l_unnamed_11 llvm_cbe_subcache72_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;
  struct l_unnamed_1 _216;
  uint64_t _217;
  uint32_t _218;
  struct l_unnamed_12 llvm_cbe__augmented79_2e_i_2e_i;
  struct l_unnamed_13 llvm_cbe_subcache80_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;
  struct l_unnamed_1 _219;
  uint64_t _220;
  uint32_t _221;
  struct l_unnamed_14 llvm_cbe__augmented91_2e_i_2e_i;
  struct l_unnamed_15 llvm_cbe_subcache92_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  struct l_unnamed_1 _222;
  uint64_t _223;
  uint32_t _224;
  uint64_t _225;
  void* llvm_cbe__27_ipl_2e_i_2e_i;
  void* _226;
  double _227;
  double _228;
  uint32_t llvm_cbe__2e_pre_2e_i_2e_pre;
  uint64_t llvm_cbe__2e_pre;
  uint64_t _229;
  uint64_t _229__PHI_TEMPORARY;
  double _230;
  double _231;
  uint32_t llvm_cbe__2e_pre80_2e_i_2e_pre;
  struct l_unnamed_16 llvm_cbe__augmented97_2e_i_2e_i;
  struct l_unnamed_17 llvm_cbe_subcache98_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_2_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_3_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_4_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_6_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_7_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_8_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_9_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_10_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_11_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_12_2e_extract_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe_subcache98_2e_fca_2e_14_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_15_2e_extract_2e_i_2e_i;
  double llvm_cbe_subcache98_2e_fca_2e_16_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe_subcache98_2e_fca_2e_17_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_18_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_19_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_20_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_21_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_22_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_23_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_24_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_25_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_26_2e_extract_2e_i_2e_i;
  void* llvm_cbe_subcache98_2e_fca_2e_27_2e_extract_2e_i_2e_i;
  struct l_unnamed_1 _232;
  void* llvm_cbe__2e_fca_2e_0_2e_extract_2e_i_2e_i;
  uint64_t llvm_cbe__2e_fca_2e_1_2e_extract_2e_i_2e_i;
  void* llvm_cbe__27_ac99_2e_fca_2e_0_2e_extract_2e_i_2e_i;
  uint32_t _233;
  uint32_t llvm_cbe__2e_sink112_2e_i;
  uint32_t llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i;
  void* llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i;
  double llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i;
  uint64_t llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i;
  double llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  uint32_t _234;
  uint32_t _234__PHI_TEMPORARY;
  void* _235;
  void* _236;
  void* llvm_cbe__cache_2e_0_2e_i_2e_i;
  void* llvm_cbe__cache_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv2_2e_i_2e_i;
  uint64_t llvm_cbe_iv2_2e_i_2e_i__PHI_TEMPORARY;
  void* _237;
  void* _237__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next3_2e_i_2e_i;
  uint64_t _238;
  uint64_t _239;
  void* _240;
  void* _241;
  void* _241__PHI_TEMPORARY;
  void* _242;
  uint32_t _243;
  void* llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i;
  void* llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint32_t _244;
  uint32_t _244__PHI_TEMPORARY;
  double _245;
  uint32_t _246;
  uint8_t llvm_cbe_spec_2e_select_2e_i;
  void* llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i;
  void* llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i;
  void* llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i;
  void* llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i;
  void* llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__cache195_2e_0_2e_i_2e_i;
  double llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i;
  uint64_t llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i;
  void* llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint8_t llvm_cbe__cache216_2e_0_2e_i_2e_i;
  uint8_t llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint8_t llvm_cbe__cache218_2e_0_2e_i_2e_i;
  uint8_t llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  uint8_t llvm_cbe__cache230_2e_0_2e_i_2e_i;
  uint8_t llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* _247;
  double _248;
  double llvm_cbe__cache16_2e_0_2e_i_2e_i_2e_i;
  double _249;
  double _250;
  uint64_t _251;
  uint64_t _252;
  uint64_t llvm_cbe_iv5_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _253;
  llvm_cbe_bool _254;
  uint64_t llvm_cbe_iv_2e_next6_2e_i_2e_i_2e_i;
  uint64_t _255;
  void* _256;
  void* _257;
  void* llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_1;
  double _258;
  uint64_t _259;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* _260;
  void* _261;
  void* llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i;
  double _262;
  double llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* _263;
  void* _264;
  void* llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_prol;
  double _265;
  uint64_t _266;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr__PHI_TEMPORARY;
  double llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _267;
  double llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe__unwrap41_2e_i_2e_i_2e_i;
  void* llvm_cbe__27_ipg39_unwrap_2e_i_2e_i_2e_i;
  double _268;
  double llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _269;
  double _270;
  double _271;
  void* _272;
  void* _273;
  void* llvm_cbe__27_ipg56_unwrap_2e_i_2e_i_2e_i;
  double _274;
  double _275;
  uint64_t _276;
  uint64_t llvm_cbe_smax_2e_i;
  double _277;
  uint64_t _278;
  double _279;
  double _280;
  double _281;
  double _282;
  double _283;
  double _284;
  void* llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i;
  void* llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _285;
  uint64_t llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i;
  uint64_t _286;
  uint64_t _287;
  void* _288;
  void* _289;
  void* _289__PHI_TEMPORARY;
  double _290;
  void* _291;
  uint64_t llvm_cbe_iv8_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _292;
  double _293;
  double _294;
  double _295;
  void* _296;
  llvm_cbe_bool _297;
  double llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _298;
  double llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _299;
  double llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i__PHI_TEMPORARY;
  void* _300;
  void* _301;
  void* llvm_cbe__27_ipg47_unwrap_2e_i_2e_i_2e_i;
  double _302;
  double _303;
  double llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _304;
  double llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_pre174_2e_i_2e_i_2e_i;
  double llvm_cbe__unwrap63_2e_i_2e_i_2e_i;
  double _305;
  double _306;
  double _307;
  void* _308;
  double llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_i_2e_i;
  double _309;
  double _310;
  llvmBitCastUnion llvm_cbe__unwrap17_2e_i_2e_i_2e_i_2e_i__BITCAST_TEMPORARY;
  llvm_cbe_bool llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i;
  double _311;
  double _312;
  double _313;
  double _314;
  uint64_t _315;
  void* _316;
  void* _316__PHI_TEMPORARY;
  double llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  double llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  double llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _317;
  double _317__PHI_TEMPORARY;
  double _318;
  double _318__PHI_TEMPORARY;
  double llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _319;
  double _320;
  double _321;
  double _322;
  double _323;
  double _324;
  void* _325;
  void* _325__PHI_TEMPORARY;
  double llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _326;
  uint64_t _327;
  double llvm_cbe__2e_pre_2e_i_2e_i_2e_i;
  double llvm_cbe__2e_pre173_2e_i_2e_i_2e_i;
  double llvm_cbe__2e_pre175_2e_i_2e_i_2e_i;
  double llvm_cbe__2e_pre177_2e_i_2e_i_2e_i;
  double _328;
  void* llvm_cbe_forfree131_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree160_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree165_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree177_2e_i_2e_i_2e_i;
  void* _329;
  void* _329__PHI_TEMPORARY;
  double llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _330;
  void* _331;
  void* _331__PHI_TEMPORARY;
  uint64_t llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  double llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _332;
  double _333;
  double _334;
  void* _335;
  void* _336;
  void* _337;
  void* _338;
  void* llvm_cbe__27_ipg119_unwrap_2e_i_2e_i_2e_i;
  double _339;
  void* _340;
  void* _340__PHI_TEMPORARY;
  double llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__unwrap140_2e_i_2e_i_2e_i;
  double _341;
  double _342;
  double _343;
  double _344;
  void* _345;
  double _346;
  double _347;
  uint64_t llvm_cbe__2e_pre178_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_smax_2e_i_2e_i_2e_i;
  double _348;
  double llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _349;
  double _350;
  void* llvm_cbe__27_ipg25_unwrap_2e_i80_2e_i_2e_i;
  double _351;
  double _352;
  double _353;
  uint64_t _354;
  uint64_t _355;
  uint64_t _356;
  uint64_t _356__PHI_TEMPORARY;
  uint64_t _357;
  void* _358;
  void* _359;
  uint64_t _360;
  uint64_t llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _361;
  uint64_t _362;
  llvm_cbe_bool _363;
  llvm_cbe_bool llvm_cbe__2e_not281_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_invariant_2e_op_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_indvars_2e_iv_2e_next_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i;
  void* llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_2e_i96_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_2e_i96_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i;
  uint64_t _364;
  uint64_t _365;
  void* _366;
  void* _367;
  void* _367__PHI_TEMPORARY;
  uint64_t _368;
  llvm_cbe_bool _369;
  uint64_t _370;
  uint64_t _371;
  uint64_t _372;
  uint64_t _373;
  uint64_t llvm_cbe_smin_2e_i_2e_i_2e_i;
  uint64_t _374;
  uint64_t llvm_cbe_iv10_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next11_2e_i_2e_i_2e_i;
  double _375;
  double _376;
  llvm_cbe_bool _377;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_ipg67_unwrap_2e_i_2e_i_2e_i;
  double _378;
  double llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_ipg86_unwrap_2e_i_2e_i_2e_i;
  double _379;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _380;
  void* _381;
  void* _381__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_ipg101_unwrap_2e_i_2e_i_2e_i;
  double _382;
  void* _383;
  void* _383__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _384;
  void* _385;
  void* _385__PHI_TEMPORARY;
  void* llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i;
  void* llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _386;
  void* _387;
  void* _387__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe_forfree168_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree316_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree321_2e_i_2e_i_2e_i;
  void* llvm_cbe_forfree326_2e_i_2e_i_2e_i;
  void* _388;
  void* _388__PHI_TEMPORARY;
  double llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _389;
  uint64_t llvm_cbe__2e_pre_2e_i106_2e_i_2e_i;
  void* _390;
  void* _390__PHI_TEMPORARY;
  uint64_t _391;
  uint64_t _391__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* _392;
  double _393;
  double _394;
  void* _395;
  void* _396;
  void* _397;
  void* _398;
  uint64_t llvm_cbe_iv_2e_next11_unwrap_2e_neg297_2e_i_2e_i_2e_i;
  void* llvm_cbe__27_ipg154_unwrap_2e_i_2e_i_2e_i;
  void* _399;
  double _400;
  double _401;
  void* _402;
  void* llvm_cbe__27_ipg188_unwrap_2e_i_2e_i_2e_i;
  double _403;
  void* _404;
  void* _404__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _405;
  double _406;
  double _407;
  void* _408;
  void* llvm_cbe__27_ipg214_unwrap_2e_i_2e_i_2e_i;
  double _409;
  double _410;
  double _411;
  double _412;
  double _413;
  double _414;
  uint64_t _415;
  double _416;
  double _417;
  double _418;
  uint64_t _419;
  uint64_t _420;
  double _421;
  void* _422;
  void* _422__PHI_TEMPORARY;
  double llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i;
  uint64_t llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool _423;
  double _424;
  double _425;
  uint64_t llvm_cbe_iv_2e_i117_2e_i_2e_i;
  uint64_t llvm_cbe_iv_2e_i117_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next_2e_i118_2e_i_2e_i;
  uint64_t _426;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i;
  void* llvm_cbe__27_ipg27_unwrap_2e_i_2e_i_2e_i;
  double _427;
  void* _428;
  void* _429;
  void* llvm_cbe__27_ipg30_unwrap_2e_i_2e_i_2e_i;
  double _430;
  double llvm_cbe__27_de147_2e_0_2e_i_2e_i;
  double llvm_cbe__27_de147_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  double _431;
  double llvm_cbe__27_de152_2e_0_2e_i_2e_i;
  double llvm_cbe__27_de152_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__unwrap167_2e_i_2e_i;
  double _432;
  double llvm_cbe__27_de152_2e_1_2e_i_2e_i;
  double llvm_cbe__27_de152_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de171_2e_0_2e_i_2e_i;
  double llvm_cbe__27_de171_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__27_ipg173_unwrap_2e_i_2e_i;
  double _433;
  double llvm_cbe__27_de182_2e_0_2e_i_2e_i;
  double llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i;
  void* llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_i132_2e_i_2e_i;
  uint64_t llvm_cbe_iv_2e_i132_2e_i_2e_i__PHI_TEMPORARY;
  void* _434;
  void* _434__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i;
  uint64_t _435;
  uint64_t _436;
  void* _437;
  void* _438;
  void* _438__PHI_TEMPORARY;
  llvm_cbe_bool _439;
  llvm_cbe_bool _440;
  llvm_cbe_bool _441;
  uint64_t _442;
  void* llvm_cbe__27_il_phi31_2e_i_2e_i_2e_i;
  void* _443;
  void* _443__PHI_TEMPORARY;
  llvm_cbe_bool _444;
  double llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i;
  double llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i__PHI_TEMPORARY;
  double _445;
  double llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i;
  double llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t _446;
  double llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  void* _447;
  void* _448;
  uint64_t _449;
  void* llvm_cbe__27_ipg98_unwrap_2e_i_2e_i_2e_i;
  double _450;
  double llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _451;
  double _452;
  double _453;
  struct l_unnamed_18 llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i;
  double _454;
  double _455;
  double _456;
  double _457;
  double _458;
  llvmBitCastUnion _459__BITCAST_TEMPORARY;
  double llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _460;
  double llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _461;
  double llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _462;
  double _463;
  double llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double _464;
  double _465;
  double llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  double llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;
  double llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool _466;
  llvm_cbe_bool _467;
  llvm_cbe_bool _468;
  uint64_t _469;
  llvm_cbe_bool _470;
  void* llvm_cbe__27_ipg132_unwrap_2e_i_2e_i_2e_i;
  double _471;
  double _472;
  double _473;
  double _474;
  double llvm_cbe__unwrap200_2e_i_2e_i;
  double _475;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  void* llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i;
  double _476;
  uint64_t _477;
  void* llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_1;
  double _478;
  uint64_t _479;
  uint64_t llvm_cbe__unwrap222_2e_i_2e_i;
  void* llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_prol;
  double _480;
  uint64_t _481;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr;
  uint64_t llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr__PHI_TEMPORARY;

  if ((((int64_t)_156) > ((int64_t)UINT64_C(0)))) {
    goto _482;
  } else {
    goto _483;
  }

_482:
  _181 = memset(_172, 0, (_156 << 3));
  goto _483;

_483:
  llvm_cbe_calloc_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _182 =  /*tail*/ malloc(16);
  _183 =  /*tail*/ malloc(16);
  _184 = memset((&llvm_cbe__27_mi50_2e_i_2e_i), 0, 32);
  llvm_cbe__27_mi49_2e_i_2e_i =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi49_2e_i_2e_i) = 0;
  _185 =  /*tail*/ malloc(8);
  llvm_cbe_calloc33_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _186 =  /*tail*/ malloc(16);
  _187 = memset((&llvm_cbe__27_mi47_2e_i_2e_i), 0, 24);
  _188 = memset((&llvm_cbe__27_mi46_2e_i_2e_i), 0, 64);
  _189 = memset((&llvm_cbe__27_mi45_2e_i_2e_i), 0, 40);
  llvm_cbe_calloc34_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _190 =  /*tail*/ malloc(16);
  llvm_cbe__27_mi43_2e_i_2e_i =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi43_2e_i_2e_i) = 0;
  _191 =  /*tail*/ malloc(8);
  _192 = memset((&llvm_cbe__27_mi42_2e_i_2e_i), 0, 32);
  _193 = memset((&llvm_cbe__27_mi41_2e_i_2e_i), 0, 16);
  _194 = memset((&llvm_cbe__27_mi40_2e_i_2e_i), 0, 40);
  llvm_cbe_calloc35_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _195 =  /*tail*/ malloc(16);
  _196 =  /*tail*/ malloc(8);
  _197 = memset((&llvm_cbe__27_mi38_2e_i_2e_i), 0, 16);
  _198 =  /*tail*/ malloc(8);
  llvm_cbe__27_mi37_2e_i_2e_i =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi37_2e_i_2e_i) = 0;
  _199 =  /*tail*/ malloc(8);
  _200 =  /*tail*/ malloc(8);
  llvm_cbe_calloc36_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _201 =  /*tail*/ malloc(16);
  llvm_cbe__27_mi35_2e_i_2e_i =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi35_2e_i_2e_i) = 0;
  _202 =  /*tail*/ malloc(8);
  llvm_cbe_calloc37_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _203 =  /*tail*/ malloc(16);
  _204 =  /*tail*/ malloc(8);
  llvm_cbe_calloc38_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _205 =  /*tail*/ malloc(16);
  llvm_cbe__27_mi32_2e_i_2e_i =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi32_2e_i_2e_i) = 0;
  _206 =  /*tail*/ malloc(8);
  llvm_cbe_calloc39_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  _207 =  /*tail*/ malloc(16);
  llvm_cbe_calloc40_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  llvm_cbe_calloc41_2e_i_2e_i =  /*tail*/ calloc(1, 16);
  *(uint64_t*)_196 = _163;
  *(uint64_t*)_198 = _164;
  *(uint64_t*)_200 = _168;
  *(double*)_202 = _169;
  *(uint64_t*)_204 = _170;
  *(double*)_206 = _171;
  if ((((int64_t)_156) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _484;
  }

_484:
  if (((_155 == ((void*)/*NULL*/0)) & (_156 != UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _485;
  }

_485:
  *(void**)llvm_cbe_calloc39_2e_i_2e_i = _172;
  *(void**)_207 = _155;
  _208 = ((&((uint8_t*)_207)[((int64_t)8)]));
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc39_2e_i_2e_i)[((int64_t)8)]))) = _156;
  *(uint64_t*)_208 = _156;
  if ((((int64_t)_158) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _486;
  }

_486:
  if (((_157 == ((void*)/*NULL*/0)) & (_158 != UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _487;
  }

_487:
  *(void**)llvm_cbe_calloc38_2e_i_2e_i = _157;
  *(void**)_205 = _157;
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc38_2e_i_2e_i)[((int64_t)8)]))) = _158;
  *(uint64_t*)(((&((uint8_t*)_205)[((int64_t)8)]))) = _158;
  if ((((int64_t)_160) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _488;
  }

_488:
  if (((_159 == ((void*)/*NULL*/0)) & (_160 != UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _489;
  }

_489:
  *(void**)llvm_cbe_calloc37_2e_i_2e_i = _159;
  *(void**)_203 = _159;
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc37_2e_i_2e_i)[((int64_t)8)]))) = _160;
  *(uint64_t*)(((&((uint8_t*)_203)[((int64_t)8)]))) = _160;
  if ((((int64_t)_162) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _490;
  }

_490:
  if (((_161 == ((void*)/*NULL*/0)) & (_162 != UINT64_C(0)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _491;
  }

_491:
  *(void**)llvm_cbe_calloc36_2e_i_2e_i = _161;
  *(void**)_201 = _161;
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc36_2e_i_2e_i)[((int64_t)8)]))) = _162;
  *(uint64_t*)(((&((uint8_t*)_201)[((int64_t)8)]))) = _162;
  *((void**)&llvm_cbe__27_mi38_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_173) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi38_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc39_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_173))[((int64_t)8)]))) = _207;
  llvm_cbe__augmented_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv((&_173), (&llvm_cbe__27_mi38_2e_i_2e_i));
  llvm_cbe_subcache_2e_i_2e_i = (llvm_cbe__augmented_2e_i_2e_i.field0);
  llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache_2e_i_2e_i.field0);
  llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache_2e_i_2e_i.field1);
  llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache_2e_i_2e_i.field2);
  llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache_2e_i_2e_i.field3);
  llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache_2e_i_2e_i.field4);
  *(double*)_199 = ((llvm_cbe__augmented_2e_i_2e_i.field1));
  _209 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_209 == 0u)) {
    goto _492;
  } else {
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _209;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_492:
  *((void**)&llvm_cbe__27_mi41_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_175) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi41_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc36_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_175))[((int64_t)8)]))) = _201;
  llvm_cbe__augmented56_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv((&_175), (&llvm_cbe__27_mi41_2e_i_2e_i));
  llvm_cbe_subcache57_2e_i_2e_i = (llvm_cbe__augmented56_2e_i_2e_i.field0);
  llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field2);
  llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field3.field0);
  llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field3.field1);
  llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field3.field2);
  llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field3.field3);
  llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field3.field4);
  llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field4.field0);
  llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field4.field1);
  llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field5.field0);
  llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field6);
  llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field8);
  llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field9);
  llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field10);
  llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field11);
  llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field12);
  llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field13);
  llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field14);
  llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field15);
  llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i = (llvm_cbe_subcache57_2e_i_2e_i.field16);
  _210 = (llvm_cbe__augmented56_2e_i_2e_i.field1);
  *(void**)llvm_cbe_calloc35_2e_i_2e_i = ((((llvm_cbe__augmented56_2e_i_2e_i.field2)).field0));
  *(void**)_195 = ((_210.field0));
  _211 = (_210.field1);
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc35_2e_i_2e_i)[((int64_t)8)]))) = _211;
  *(uint64_t*)(((&((uint8_t*)_195)[((int64_t)8)]))) = _211;
  _212 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_212 == 0u)) {
    goto _493;
  } else {
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _212;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_493:
  *((void**)&llvm_cbe__27_mi45_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_177) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi45_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc35_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_177))[((int64_t)8)]))) = _195;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi45_2e_i_2e_i))[((int64_t)16)]))) = llvm_cbe__27_mi37_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_177))[((int64_t)16)]))) = _199;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi45_2e_i_2e_i))[((int64_t)24)]))) = llvm_cbe__27_mi35_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_177))[((int64_t)24)]))) = _202;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi45_2e_i_2e_i))[((int64_t)32)]))) = _204;
  *(void**)(((&((uint8_t*)(&_177))[((int64_t)32)]))) = _204;
  llvm_cbe__augmented59_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv((&_177), (&llvm_cbe__27_mi45_2e_i_2e_i));
  llvm_cbe_subcache60_2e_i_2e_i = (llvm_cbe__augmented59_2e_i_2e_i.field0);
  llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field0);
  llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field1);
  llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field2);
  llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field3.field0);
  llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field3.field1);
  llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field3.field2);
  llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field4);
  llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field5);
  llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field6);
  llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field7);
  llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field8);
  llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field9);
  llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field10);
  llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field11);
  llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field12);
  llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field13);
  llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field14);
  llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field15);
  llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field16);
  llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field17);
  llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field18);
  llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i = (llvm_cbe_subcache60_2e_i_2e_i.field19);
  *(double*)_191 = ((llvm_cbe__augmented59_2e_i_2e_i.field1));
  _213 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_213 == 0u)) {
    goto _494;
  } else {
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _213;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_494:
  *((void**)&llvm_cbe__27_mi47_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_179) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi47_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc38_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_179))[((int64_t)8)]))) = _205;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi47_2e_i_2e_i))[((int64_t)16)]))) = _200;
  *(void**)(((&((uint8_t*)(&_179))[((int64_t)16)]))) = _200;
  llvm_cbe__augmented65_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv((&_179), (&llvm_cbe__27_mi47_2e_i_2e_i));
  llvm_cbe_subcache66_2e_i_2e_i = (llvm_cbe__augmented65_2e_i_2e_i.field0);
  llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field1);
  llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field2);
  llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field3);
  llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field4);
  llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field5.field0);
  llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field5.field2);
  llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field7);
  llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache66_2e_i_2e_i.field8);
  _214 = (llvm_cbe__augmented65_2e_i_2e_i.field1);
  _215 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_215 == 0u)) {
    goto _495;
  } else {
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _215;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_495:
  *(double*)_185 = 0;
  *(uint64_t*)_183 = 2;
  *(uint64_t*)(((&((uint8_t*)_183)[((int64_t)8)]))) = (llvm_add_u64(_164, _163));
  *((void**)&llvm_cbe__27_mi50_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_180) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi50_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc39_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_180))[((int64_t)8)]))) = _207;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi50_2e_i_2e_i))[((int64_t)16)]))) = llvm_cbe__27_mi43_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_180))[((int64_t)16)]))) = _191;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi50_2e_i_2e_i))[((int64_t)24)]))) = _198;
  *(void**)(((&((uint8_t*)(&_180))[((int64_t)24)]))) = _198;
  llvm_cbe__augmented71_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv((&_180), (&llvm_cbe__27_mi50_2e_i_2e_i));
  llvm_cbe_subcache72_2e_i_2e_i = (llvm_cbe__augmented71_2e_i_2e_i.field0);
  llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field0);
  llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field1);
  llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field2);
  llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field3);
  llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field4);
  llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field5);
  llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field6);
  llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field7);
  llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field8);
  llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field9);
  llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i = (llvm_cbe_subcache72_2e_i_2e_i.field10);
  _216 = (llvm_cbe__augmented71_2e_i_2e_i.field1);
  *(void**)llvm_cbe_calloc_2e_i_2e_i = ((((llvm_cbe__augmented71_2e_i_2e_i.field2)).field0));
  *(void**)_182 = ((_216.field0));
  _217 = (_216.field1);
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc_2e_i_2e_i)[((int64_t)8)]))) = _217;
  *(uint64_t*)(((&((uint8_t*)_182)[((int64_t)8)]))) = _217;
  _218 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_218 == 0u)) {
    goto _496;
  } else {
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _218;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_496:
  *((void**)&llvm_cbe__27_mi46_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_178) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)8)]))) = _183;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)8)]))) = _183;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)16)]))) = llvm_cbe__27_mi49_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)16)]))) = _185;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)24)]))) = llvm_cbe_calloc_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)24)]))) = _182;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)32)]))) = _198;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)32)]))) = _198;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)40)]))) = llvm_cbe__27_mi43_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)40)]))) = _191;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)48)]))) = llvm_cbe__27_mi37_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)48)]))) = _199;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi46_2e_i_2e_i))[((int64_t)56)]))) = llvm_cbe_calloc35_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_178))[((int64_t)56)]))) = _195;
  llvm_cbe__augmented79_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv((&_178), (&llvm_cbe__27_mi46_2e_i_2e_i));
  llvm_cbe_subcache80_2e_i_2e_i = (llvm_cbe__augmented79_2e_i_2e_i.field0);
  llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field0);
  llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field1);
  llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field2);
  llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field3);
  llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field4);
  llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field5);
  llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field6);
  llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field7);
  llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field8);
  llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field9);
  llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field10);
  llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field11);
  llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field12);
  llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field13);
  llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field14);
  llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field15);
  llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field16);
  llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field17);
  llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field18);
  llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field19);
  llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field20);
  llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i = (llvm_cbe_subcache80_2e_i_2e_i.field21);
  _219 = (llvm_cbe__augmented79_2e_i_2e_i.field1);
  *(void**)llvm_cbe_calloc33_2e_i_2e_i = ((((llvm_cbe__augmented79_2e_i_2e_i.field2)).field0));
  *(void**)_186 = ((_219.field0));
  _220 = (_219.field1);
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc33_2e_i_2e_i)[((int64_t)8)]))) = _220;
  *(uint64_t*)(((&((uint8_t*)_186)[((int64_t)8)]))) = _220;
  _221 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_221 == 0u)) {
    goto _497;
  } else {
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _221;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_497:
  *((void**)&llvm_cbe__27_mi42_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_176) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi42_2e_i_2e_i))[((int64_t)8)]))) = _196;
  *(void**)(((&((uint8_t*)(&_176))[((int64_t)8)]))) = _196;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi42_2e_i_2e_i))[((int64_t)16)]))) = llvm_cbe_calloc33_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_176))[((int64_t)16)]))) = _186;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi42_2e_i_2e_i))[((int64_t)24)]))) = _198;
  *(void**)(((&((uint8_t*)(&_176))[((int64_t)24)]))) = _198;
  llvm_cbe__augmented91_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv((&_176), (&llvm_cbe__27_mi42_2e_i_2e_i));
  llvm_cbe_subcache92_2e_i_2e_i = (llvm_cbe__augmented91_2e_i_2e_i.field0);
  llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field0);
  llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field1);
  llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field2);
  llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field3);
  llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field4);
  llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field5);
  llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field6);
  llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field7);
  llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field8);
  llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache92_2e_i_2e_i.field9);
  _222 = (llvm_cbe__augmented91_2e_i_2e_i.field1);
  *(void**)llvm_cbe_calloc34_2e_i_2e_i = ((((llvm_cbe__augmented91_2e_i_2e_i.field2)).field0));
  *(void**)_190 = ((_222.field0));
  _223 = (_222.field1);
  *(uint64_t*)(((&((uint8_t*)llvm_cbe_calloc34_2e_i_2e_i)[((int64_t)8)]))) = _223;
  *(uint64_t*)(((&((uint8_t*)_190)[((int64_t)8)]))) = _223;
  _224 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((_224 == 0u)) {
    goto _498;
  } else {
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = _224;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

_498:
  _225 = *(uint64_t*)_208;
  if ((((int64_t)_225) < ((int64_t)UINT64_C(1)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _499;
  }

_499:
  llvm_cbe__27_ipl_2e_i_2e_i = *(void**)llvm_cbe_calloc39_2e_i_2e_i;
  _226 = *(void**)_207;
  _227 = *(double*)_226;
  if ((llvm_fcmp_olt(_166, 0))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 4;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _500;
  }

_500:
  if ((llvm_fcmp_ugt(_166, 0))) {
    _229__PHI_TEMPORARY = _225;   /* for PHI node */
    goto llvm_cbe_cdce_2e_end_2e_thread_2e_i;
  } else {
    goto llvm_cbe_cdce_2e_end;
  }

llvm_cbe_cdce_2e_end:
  _228 =  /*tail*/ log(_166);
  llvm_cbe__2e_pre_2e_i_2e_pre = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((llvm_cbe__2e_pre_2e_i_2e_pre == 0u)) {
    goto llvm_cbe_cdce_2e_end_2e_cdce_2e_end_2e_thread_2e_i_crit_edge;
  } else {
    llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = llvm_cbe__2e_pre_2e_i_2e_pre;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

llvm_cbe_cdce_2e_end_2e_cdce_2e_end_2e_thread_2e_i_crit_edge:
  llvm_cbe__2e_pre = *(uint64_t*)_208;
  _229__PHI_TEMPORARY = llvm_cbe__2e_pre;   /* for PHI node */
  goto llvm_cbe_cdce_2e_end_2e_thread_2e_i;

llvm_cbe_cdce_2e_end_2e_thread_2e_i:
  _229 = _229__PHI_TEMPORARY;
  if ((((int64_t)_229) < ((int64_t)UINT64_C(2)))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _501;
  }

_501:
  _230 = *(double*)(((&((uint8_t*)_226)[((int64_t)8)])));
  if ((llvm_fcmp_olt(_167, 0))) {
    llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY = 4;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY = _230;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i;
  } else {
    goto _502;
  }

_502:
  if ((llvm_fcmp_ugt(_167, 0))) {
    goto llvm_cbe_cdce_2e_end7_2e_thread_2e_i;
  } else {
    goto llvm_cbe_cdce_2e_end2;
  }

llvm_cbe_cdce_2e_end2:
  _231 =  /*tail*/ log(_167);
  llvm_cbe__2e_pre80_2e_i_2e_pre = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  if ((llvm_cbe__2e_pre80_2e_i_2e_pre == 0u)) {
    goto llvm_cbe_cdce_2e_end7_2e_thread_2e_i;
  } else {
    llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i__PHI_TEMPORARY = _230;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _234__PHI_TEMPORARY = llvm_cbe__2e_pre80_2e_i_2e_pre;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i_2e_i;
  }

llvm_cbe_cdce_2e_end7_2e_thread_2e_i:
  *((void**)&llvm_cbe__27_mi40_2e_i_2e_i) = llvm_cbe_calloc40_2e_i_2e_i;
  *((void**)&_174) = llvm_cbe_calloc41_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi40_2e_i_2e_i))[((int64_t)8)]))) = llvm_cbe_calloc38_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_174))[((int64_t)8)]))) = _205;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi40_2e_i_2e_i))[((int64_t)16)]))) = llvm_cbe_calloc34_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_174))[((int64_t)16)]))) = _190;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi40_2e_i_2e_i))[((int64_t)24)]))) = llvm_cbe_calloc37_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_174))[((int64_t)24)]))) = _203;
  *(void**)(((&((uint8_t*)(&llvm_cbe__27_mi40_2e_i_2e_i))[((int64_t)32)]))) = llvm_cbe__27_mi32_2e_i_2e_i;
  *(void**)(((&((uint8_t*)(&_174))[((int64_t)32)]))) = _206;
  llvm_cbe__augmented97_2e_i_2e_i = augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv((&_174), (&llvm_cbe__27_mi40_2e_i_2e_i));
  llvm_cbe_subcache98_2e_i_2e_i = (llvm_cbe__augmented97_2e_i_2e_i.field0);
  llvm_cbe_subcache98_2e_fca_2e_0_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field0);
  llvm_cbe_subcache98_2e_fca_2e_1_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field1);
  llvm_cbe_subcache98_2e_fca_2e_2_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field2);
  llvm_cbe_subcache98_2e_fca_2e_3_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field3);
  llvm_cbe_subcache98_2e_fca_2e_4_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field4);
  llvm_cbe_subcache98_2e_fca_2e_6_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field6);
  llvm_cbe_subcache98_2e_fca_2e_7_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field7);
  llvm_cbe_subcache98_2e_fca_2e_8_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field8);
  llvm_cbe_subcache98_2e_fca_2e_9_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field9);
  llvm_cbe_subcache98_2e_fca_2e_10_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field10);
  llvm_cbe_subcache98_2e_fca_2e_11_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field11);
  llvm_cbe_subcache98_2e_fca_2e_12_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field12);
  llvm_cbe_subcache98_2e_fca_2e_14_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field14);
  llvm_cbe_subcache98_2e_fca_2e_15_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field15);
  llvm_cbe_subcache98_2e_fca_2e_16_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field16);
  llvm_cbe_subcache98_2e_fca_2e_17_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field17);
  llvm_cbe_subcache98_2e_fca_2e_18_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field18);
  llvm_cbe_subcache98_2e_fca_2e_19_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field19);
  llvm_cbe_subcache98_2e_fca_2e_20_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field20);
  llvm_cbe_subcache98_2e_fca_2e_21_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field21);
  llvm_cbe_subcache98_2e_fca_2e_22_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field22);
  llvm_cbe_subcache98_2e_fca_2e_23_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field23);
  llvm_cbe_subcache98_2e_fca_2e_24_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field24);
  llvm_cbe_subcache98_2e_fca_2e_25_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field25);
  llvm_cbe_subcache98_2e_fca_2e_26_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field26);
  llvm_cbe_subcache98_2e_fca_2e_27_2e_extract_2e_i_2e_i = (llvm_cbe_subcache98_2e_i_2e_i.field27);
  _232 = (llvm_cbe__augmented97_2e_i_2e_i.field1);
  llvm_cbe__2e_fca_2e_0_2e_extract_2e_i_2e_i = (_232.field0);
  llvm_cbe__2e_fca_2e_1_2e_extract_2e_i_2e_i = (_232.field1);
  llvm_cbe__27_ac99_2e_fca_2e_0_2e_extract_2e_i_2e_i = (((llvm_cbe__augmented97_2e_i_2e_i.field2)).field0);
  _233 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_ipl_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache92_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache80_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache72_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = _214;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache66_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_7_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_5_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache60_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_13_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_12_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_11_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_10_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_9_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_8_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_6_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_5_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_4_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_3_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache57_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_4_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_3_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_2_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_14_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_15_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_16_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_17_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_18_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_19_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_20_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_21_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_22_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_23_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_24_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_25_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_26_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_subcache98_2e_fca_2e_27_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_fca_2e_1_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_ac99_2e_fca_2e_0_2e_extract_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY = _226;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY = _227;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i__PHI_TEMPORARY = _230;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  _234__PHI_TEMPORARY = _233;   /* for PHI node */
  goto llvm_cbe__2e_loopexit_2e_i_2e_i;

llvm_cbe__2e_loopexit_2e_i_2e_sink_2e_split_2e_i:
  llvm_cbe__2e_sink112_2e_i = llvm_cbe__2e_sink112_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i = llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i__PHI_TEMPORARY;
  *(uint32_t*)llvm_cbe_calloc40_2e_i_2e_i = llvm_cbe__2e_sink112_2e_i;
  *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i = llvm_cbe__2e_sink112_2e_i;
  llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_ph_2e_i;   /* for PHI node */
  _234__PHI_TEMPORARY = llvm_cbe__2e_sink112_2e_i;   /* for PHI node */
  goto llvm_cbe__2e_loopexit_2e_i_2e_i;

llvm_cbe__2e_loopexit_2e_i_2e_i:
  llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i = llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  _234 = _234__PHI_TEMPORARY;
  _235 = ((&((uint8_t*)llvm_cbe_calloc41_2e_i_2e_i)[((int64_t)8)]));
  _236 = *(void**)_235;
  if ((_236 == ((void*)/*NULL*/0))) {
    _244__PHI_TEMPORARY = _234;   /* for PHI node */
    goto llvm_cbe_augmented_rk_epinow2_status_raw_2e_exit_2e_i;
  } else {
    llvm_cbe__cache_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe_iv2_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _237__PHI_TEMPORARY = _236;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i_2e_i;
  }

  do {     /* Syntactic loop '.preheader.i.i' to make GCC happy */
llvm_cbe__2e_preheader_2e_i_2e_i:
  llvm_cbe__cache_2e_0_2e_i_2e_i = llvm_cbe__cache_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv2_2e_i_2e_i = llvm_cbe_iv2_2e_i_2e_i__PHI_TEMPORARY;
  _237 = _237__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next3_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv2_2e_i_2e_i, 1);
  _238 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next3_2e_i_2e_i);
  if ((((llvm_cbe_iv2_2e_i_2e_i & 1) == UINT64_C(0)) & (((uint64_t)_238) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i_2e_i_2e_i;
  } else {
    _241__PHI_TEMPORARY = llvm_cbe__cache_2e_0_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i;
  }

llvm_cbe_grow_2e_i_2e_i_2e_i:
  _239 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next3_2e_i_2e_i, 1);
  _240 =  /*tail*/ realloc(llvm_cbe__cache_2e_0_2e_i_2e_i, (8 << (llvm_sub_u64(64, _239))));
  _241__PHI_TEMPORARY = _240;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i;

llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i:
  _241 = _241__PHI_TEMPORARY;
  _242 = *(void**)(((&((uint8_t*)_237)[((int64_t)8)])));
  *(void**)(((&((void**)_241)[((int64_t)llvm_cbe_iv2_2e_i_2e_i)]))) = _242;
  if ((_242 == ((void*)/*NULL*/0))) {
    goto _503;
  } else {
    llvm_cbe__cache_2e_0_2e_i_2e_i__PHI_TEMPORARY = _241;   /* for PHI node */
    llvm_cbe_iv2_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next3_2e_i_2e_i;   /* for PHI node */
    _237__PHI_TEMPORARY = _242;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop '.preheader.i.i' */
_503:
  _243 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i__PHI_TEMPORARY = _241;   /* for PHI node */
  _244__PHI_TEMPORARY = _243;   /* for PHI node */
  goto llvm_cbe_augmented_rk_epinow2_status_raw_2e_exit_2e_i;

llvm_cbe_augmented_rk_epinow2_status_raw_2e_exit_2e_i:
  llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i = llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  _244 = _244__PHI_TEMPORARY;
  _245 = llvm_select_f64((_244 == 0u), 1, 0);
  if ((((int64_t)_156) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 10;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _504;
  }

_504:
  if (((_155 == ((void*)/*NULL*/0)) & (_156 != UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 10;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _505;
  }

_505:
  if ((((int64_t)_158) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _506;
  }

_506:
  if (((_157 == ((void*)/*NULL*/0)) & (_158 != UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _507;
  }

_507:
  if ((((int64_t)_160) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _508;
  }

_508:
  if (((_159 == ((void*)/*NULL*/0)) & (_160 != UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _509;
  }

_509:
  if ((((int64_t)_162) < ((int64_t)UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 4;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _510;
  }

_510:
  if (((_161 == ((void*)/*NULL*/0)) & (_162 != UINT64_C(0)))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 4;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _511;
  }

_511:
  if (llvm_cbe__2e_sroa_2e_360_2e_1_2e_i_2e_i) {
    goto _512;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 5;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_512:
  if (llvm_cbe__2e_sroa_2e_362_2e_1_2e_i_2e_i) {
    goto _513;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 6;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_513:
  if (llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i) {
    goto _514;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_514:
  if (llvm_cbe__2e_sroa_2e_366_2e_1_2e_i_2e_i) {
    goto _515;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_515:
  if (llvm_cbe__2e_sroa_2e_368_2e_1_2e_i_2e_i) {
    goto _516;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 7;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_516:
  if (llvm_cbe__2e_sroa_2e_370_2e_1_2e_i_2e_i) {
    goto _517;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_517:
  if (llvm_cbe__2e_sroa_2e_372_2e_1_2e_i_2e_i) {
    goto _518;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_518:
  if (llvm_cbe__2e_sroa_2e_374_2e_1_2e_i_2e_i) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _519;
  }

_519:
  if ((llvm_fcmp_olt(_166, 0))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _520;
  }

_520:
  if (llvm_cbe__2e_sroa_2e_380_2e_1_2e_i_2e_i) {
    goto _521;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 2;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_521:
  if (llvm_cbe__2e_sroa_2e_382_2e_1_2e_i_2e_i) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 2;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _522;
  }

_522:
  if ((llvm_fcmp_olt(_167, 0))) {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  } else {
    goto _523;
  }

_523:
  if (llvm_cbe__2e_sroa_2e_386_2e_1_2e_i_2e_i) {
    goto _524;
  } else {
    llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_i2_2e_i;
  }

_524:
  _246 = *(uint32_t*)llvm_cbe_calloc41_2e_i_2e_i;
  llvm_cbe_spec_2e_select_2e_i = llvm_select_u8((_246 == 0u), 9, 3);
  llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi43_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi37_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_194_2e_1_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_354_2e_1_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_352_2e_1_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY = 3;   /* for PHI node */
  llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY = 4;   /* for PHI node */
  llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_spec_2e_select_2e_i;   /* for PHI node */
  goto llvm_cbe__2e_loopexit_2e_i2_2e_i;

llvm_cbe__2e_loopexit_2e_i2_2e_i:
  llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i = llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i = llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i = llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i = llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache195_2e_0_2e_i_2e_i = llvm_cbe__cache195_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i = llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i = llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache216_2e_0_2e_i_2e_i = llvm_cbe__cache216_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache218_2e_0_2e_i_2e_i = llvm_cbe__cache218_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__cache230_2e_0_2e_i_2e_i = llvm_cbe__cache230_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  _247 = *(void**)_235;
  if ((_247 == ((void*)/*NULL*/0))) {
    goto llvm_cbe_invert38_2e_i_2e_i;
  } else {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_388_2e_0_2e_i_2e_i);
  goto llvm_cbe_invert38_2e_i_2e_i;

llvm_cbe_invert14_2e_i_2e_i:
  _248 = *(double*)llvm_cbe__27_mi37_2e_i_2e_i;
  *(double*)llvm_cbe__27_mi37_2e_i_2e_i = 0;
  llvm_cbe__cache16_2e_0_2e_i_2e_i_2e_i = llvm_select_f64(llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i, (llvm_select_f64(llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i, 0, _248)), 0);
  if ((llvm_select_llvm_cbe_bool((llvm_cbe__2e_sroa_2e_68_2e_1_2e_i_2e_i ^ 1), 1, llvm_cbe__2e_sroa_2e_70_2e_1_2e_i_2e_i))) {
    goto llvm_cbe_differk_epinow2_density_raw_2e_exit;
  } else {
    goto llvm_cbe_invert3_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert3_2e_i_2e_i_2e_i:
  _249 =  /*tail*/ exp(llvm_cbe__2e_sroa_2e_74_2e_1_2e_i_2e_i);
  if ((llvm_cbe__2e_sroa_2e_72_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_differk_epinow2_density_raw_2e_exit;
  } else {
    goto llvm_cbe_invert3_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert3_active_2e_i_2e_i_2e_i:
  _250 = *(double*)llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i;
  *(double*)llvm_cbe__2e_sroa_2e_66_2e_1_2e_i_2e_i = (_250 + (_249 * llvm_cbe__cache16_2e_0_2e_i_2e_i_2e_i));
  goto llvm_cbe_differk_epinow2_density_raw_2e_exit;

llvm_cbe_invert16_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_104_2e_1_2e_i_2e_i) {
    goto llvm_cbe__2e_loopexit4_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert14_2e_i_2e_i;
  }

llvm_cbe__2e_loopexit4_2e_i_2e_i_2e_i:
  _251 = llvm_add_u64(llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i, -2);
  if ((llvm_select_llvm_cbe_bool(llvm_cbe__2e_sroa_2e_112_2e_1_2e_i_2e_i, (((int64_t)llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i) > ((int64_t)UINT64_C(1))), 0))) {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i_2e_i:
  _252 = llvm_add_u64(llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i, -2);
  llvm_cbe_iv5_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_preheader_2e_i_2e_i_2e_i;

  do {     /* Syntactic loop '.preheader.i.i.i' to make GCC happy */
llvm_cbe__2e_preheader_2e_i_2e_i_2e_i:
  llvm_cbe_iv5_2e_i_2e_i_2e_i = llvm_cbe_iv5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _253 = llvm_add_u64(llvm_cbe_iv5_2e_i_2e_i_2e_i, 2);
  _254 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv5_2e_i_2e_i_2e_i)])));
  if ((llvm_select_llvm_cbe_bool(_254, 1, (((int64_t)(llvm_sub_u64(llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i, _253))) >= ((int64_t)llvm_cbe__2e_sroa_2e_94_2e_1_2e_i_2e_i))))) {
    llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv5_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert6_2e_i_2e_i_2e_i;
  } else {
    goto _525;
  }

_525:
  llvm_cbe_iv_2e_next6_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv5_2e_i_2e_i_2e_i, 1);
  if ((_253 == llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i)) {
    llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _252;   /* for PHI node */
    goto llvm_cbe_invert8_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv5_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next6_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop '.preheader.i.i.i' */
llvm_cbe_invert_2e_preheader2_2e_i_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert14_2e_i_2e_i;

  do {     /* Syntactic loop 'invert3.i58.i.i' to make GCC happy */
llvm_cbe_invert3_2e_i58_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _260 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _261 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)_261)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i)]))))[((int64_t)8)]));
  if ((_260 == llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i)) {
    goto llvm_cbe_invert2_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert3_active_2e_i59_2e_i_2e_i;
  }

llvm_cbe_invert3_active_2e_i59_2e_i_2e_i:
  _262 = *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i = (_262 + llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i);
  goto llvm_cbe_invert2_2e_i_2e_i_2e_i;

llvm_cbe_invert2_2e_i_2e_i_2e_i:
  _255 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i, -1);
  _256 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i)[((int64_t)_255)])));
  _257 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i)[((int64_t)_255)])));
  llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_1 = ((&((uint8_t*)(((&((double*)_257)[((int64_t)_255)]))))[((int64_t)8)]));
  if ((_256 == llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_1)) {
    goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_1;
  } else {
    goto llvm_cbe_invert3_active_2e_i59_2e_i_2e_i_2e_1;
  }

llvm_cbe_invert3_active_2e_i59_2e_i_2e_i_2e_1:
  _258 = *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_1;
  *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_1 = (_258 + llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i);
  goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_1;

llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_1:
  _259 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i, -2);
  if ((_255 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader2_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _259;   /* for PHI node */
    goto llvm_cbe_invert3_2e_i58_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop 'invert3.i58.i.i' */
llvm_cbe_invert4_2e_i_2e_i_2e_i:
  llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if (((((uint64_t)(llvm_add_u64(llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i, -1))) < ((uint64_t)UINT64_C(2305843009213693951))) & llvm_cbe__2e_sroa_2e_90_2e_1_2e_i_2e_i)) {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_diffe_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit_2e_i_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_82_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_84_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_86_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_88_2e_1_2e_i_2e_i);
  goto llvm_cbe_diffe_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit_2e_i_2e_i_2e_i;

llvm_cbe_diffe_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit_2e_i_2e_i_2e_i:
  if ((((int64_t)llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i) > ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_preheader;
  } else {
    goto llvm_cbe_invert14_2e_i_2e_i;
  }

llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_preheader:
  if (((llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i & 1) == UINT64_C(0))) {
    goto llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_prol;
  } else {
    llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr__PHI_TEMPORARY = _251;   /* for PHI node */
    goto llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_prol_2e_loopexit;
  }

llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_prol:
  _263 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_108_2e_1_2e_i_2e_i)[((int64_t)_251)])));
  _264 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_80_2e_1_2e_i_2e_i)[((int64_t)_251)])));
  llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_prol = ((&((uint8_t*)(((&((double*)_264)[((int64_t)_251)]))))[((int64_t)8)]));
  if ((_263 == llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_prol)) {
    goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_prol;
  } else {
    goto llvm_cbe_invert3_active_2e_i59_2e_i_2e_i_2e_prol;
  }

llvm_cbe_invert3_active_2e_i59_2e_i_2e_i_2e_prol:
  _265 = *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_prol;
  *(double*)llvm_cbe__27_ipg25_unwrap_2e_i_2e_i_2e_i_2e_prol = (_265 + llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i);
  goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_prol;

llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_prol:
  _266 = llvm_add_u64(llvm_cbe__2e_sroa_2e_106_2e_1_2e_i_2e_i, -3);
  llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr__PHI_TEMPORARY = _266;   /* for PHI node */
  goto llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_prol_2e_loopexit;

llvm_cbe_invert3_2e_i58_2e_i_2e_i_2e_prol_2e_loopexit:
  llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr = llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr__PHI_TEMPORARY;
  if ((_251 == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader2_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_1_2e_i_2e_i_2e_i_2e_unr;   /* for PHI node */
    goto llvm_cbe_invert3_2e_i58_2e_i_2e_i;
  }

llvm_cbe_invert_2e_preheader_2e_i_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_116_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i);
  llvm_cbe__27_de34_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert4_2e_i_2e_i_2e_i;

llvm_cbe_invert6_2e_i_2e_i_2e_i:
  llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i = llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert6_2e_i_2e_i_2e_i;
  }

llvm_cbe_incinvert6_2e_i_2e_i_2e_i:
  _267 = llvm_add_u64(llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i, -1);
  llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _267;   /* for PHI node */
  goto llvm_cbe_invert8_2e_i_2e_i_2e_i;

llvm_cbe_invert8_2e_i_2e_i_2e_i:
  llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i = llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__unwrap41_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i, 2);
  if ((llvm_cbe__2e_sroa_2e_92_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i)) {
    llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert8_amerge_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert8_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert8_active_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg39_unwrap_2e_i_2e_i_2e_i = ((&((double*)llvm_cbe__2e_sroa_2e_96_2e_1_2e_i_2e_i)[((int64_t)(llvm_sub_u64(llvm_cbe__2e_sroa_2e_114_2e_1_2e_i_2e_i, llvm_cbe__unwrap41_2e_i_2e_i_2e_i)))]));
  _268 = *(double*)llvm_cbe__27_ipg39_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg39_unwrap_2e_i_2e_i_2e_i = 0;
  llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _268;   /* for PHI node */
  goto llvm_cbe_invert8_amerge_2e_i_2e_i_2e_i;

llvm_cbe_invert8_amerge_2e_i_2e_i_2e_i:
  llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _269 = llvm_cbe__27_de46_2e_3_2e_i_2e_i_2e_i / llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i;
  _270 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_120_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _271 = llvm_cbe__27_de34_2e_2_2e_i_2e_i_2e_i - ((_270 * _269) / llvm_cbe__2e_sroa_2e_110_2e_1_2e_i_2e_i);
  _272 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_118_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _273 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_100_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  llvm_cbe__27_ipg56_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)_273)[((int64_t)llvm_cbe__unwrap41_2e_i_2e_i_2e_i)]))))[((int64_t)-8)]));
  if ((_272 == llvm_cbe__27_ipg56_unwrap_2e_i_2e_i_2e_i)) {
    llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _271;   /* for PHI node */
    llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert6_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert8_amerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert8_amerge_active_2e_i_2e_i_2e_i:
  _274 = *(double*)llvm_cbe__27_ipg56_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg56_unwrap_2e_i_2e_i_2e_i = (_274 + _269);
  llvm_cbe__27_de34_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _271;   /* for PHI node */
  llvm_cbe_iv5_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv5_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert6_2e_i_2e_i_2e_i;

llvm_cbe_invert18_2e_i_2e_i:
  _275 = *(double*)llvm_cbe__27_mi43_2e_i_2e_i;
  *(double*)llvm_cbe__27_mi43_2e_i_2e_i = 0;
  if (llvm_cbe__2e_sroa_2e_140_2e_1_2e_i_2e_i) {
    goto _526;
  } else {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE1_clEv_2e_exit_2e_i_2e_i;
  }

_526:
  _276 = llvm_add_u64(llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i, -1);
  if ((((int64_t)_276) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto llvm_cbe__2e_preheader_2e_i71_2e_i_2e_preheader_2e_i;
  } else {
    goto llvm_cbe__2e_loopexit5_2e_i_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_i71_2e_i_2e_preheader_2e_i:
  llvm_cbe_smax_2e_i =  /*tail*/ llvm_OC_smax_OC_i64(llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i, 0);
  if ((llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i == UINT64_C(9223372036854775808))) {
    llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_smax_2e_i;   /* for PHI node */
    goto llvm_cbe_invert2_2e_i66_2e_i_2e_i;
  } else {
    goto llvm_cbe__2e_preheader_2e_i71_2e_i_2e_preheader_2e_split_2e_i;
  }

llvm_cbe__2e_preheader_2e_i71_2e_i_2e_preheader_2e_split_2e_i:
  goto llvm_cbe__2e_loopexit5_2e_i_2e_i_2e_i;

llvm_cbe__2e_loopexit5_2e_i_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_154_2e_1_2e_i_2e_i) {
    goto _527;
  } else {
    llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i61_2e_i_2e_i;
  }

_527:
  _277 =  /*tail*/ llvm_OC_fabs_OC_f64((llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i + 1));
  if ((llvm_select_llvm_cbe_bool((((int64_t)llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i) > ((int64_t)UINT64_C(0))), (llvm_fcmp_ogt(_277, llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i)), 0))) {
    goto _528;
  } else {
    llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _275;   /* for PHI node */
    llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i61_2e_i_2e_i;
  }

_528:
  _278 = llvm_add_u64(llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i, -1);
  _279 = -(llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i);
  llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv6_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _529;

  do {     /* Syntactic loop '' to make GCC happy */
_529:
  llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i = llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_2e_i_2e_i_2e_i = llvm_cbe_iv6_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _285 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)])));
  llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv6_2e_i_2e_i_2e_i, 1);
  _286 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i);
  if ((((llvm_cbe_iv6_2e_i_2e_i_2e_i & 1) == UINT64_C(0)) & (((uint64_t)_286) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i_2e_i_2e_i_2e_i;
  } else {
    _289__PHI_TEMPORARY = llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i_2e_i;
  }

llvm_cbe_grow_2e_i_2e_i_2e_i_2e_i:
  _287 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i, 1);
  _288 =  /*tail*/ realloc(llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i, (8 << (llvm_sub_u64(64, _287))));
  _289__PHI_TEMPORARY = _288;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i_2e_i;

llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i_2e_i_2e_i:
  _289 = _289__PHI_TEMPORARY;
  if ((((int64_t)_278) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto _530;
  } else {
    goto _531;
  }

_530:
  _290 = -(_285);
  _291 = ((&((void**)llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)]));
  llvm_cbe_iv8_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _532;

  do {     /* Syntactic loop '' to make GCC happy */
_532:
  llvm_cbe_iv8_2e_i_2e_i_2e_i = llvm_cbe_iv8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _292 = llvm_sub_u64(llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i, llvm_cbe_iv8_2e_i_2e_i_2e_i);
  if ((((int64_t)_292) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe_invert_2e_loopexit_2e_i_2e_i_2e_i;
  } else {
    goto _533;
  }

_533:
  _293 = ((double)(uint64_t)llvm_cbe_iv8_2e_i_2e_i_2e_i);
  _294 = _290 * _293;
  if (((llvm_fcmp_ogt(_294, 709)) | (llvm_fcmp_olt(_294, -745)))) {
    goto llvm_cbe_cdce_2e_call3;
  } else {
    goto llvm_cbe_cdce_2e_end_2e_i_2e_i_2e_i;
  }

llvm_cbe_cdce_2e_call3:
  _295 =  /*tail*/ exp(_294);
  goto llvm_cbe_cdce_2e_end_2e_i_2e_i_2e_i;

llvm_cbe_cdce_2e_end_2e_i_2e_i_2e_i:
  _296 = *(void**)_291;
  _297 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_296)[((int64_t)llvm_cbe_iv8_2e_i_2e_i_2e_i)])));
  if (_297) {
    goto _534;
  } else {
    goto llvm_cbe_invert_2e_loopexit1_2e_i_2e_i_2e_i;
  }

_534:
  if ((llvm_cbe_iv8_2e_i_2e_i_2e_i == _278)) {
    goto llvm_cbe__2e_loopexit2_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv8_2e_i_2e_i_2e_i__PHI_TEMPORARY = (llvm_add_u64(llvm_cbe_iv8_2e_i_2e_i_2e_i, 1));   /* for PHI node */
    goto _532;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit2_2e_i_2e_i_2e_i:
  *(uint64_t*)(((&((uint64_t*)_289)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)]))) = _278;
  goto _531;

_531:
  _280 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)])));
  _281 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)])));
  _282 = (llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i * _280) + -1;
  _283 = _281 * _279;
  _284 =  /*tail*/ llvm_OC_fabs_OC_f64((_282 / _283));
  if ((llvm_select_llvm_cbe_bool((((int64_t)llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_146_2e_1_2e_i_2e_i)), (llvm_fcmp_ogt(_284, llvm_cbe__2e_sroa_2e_144_2e_1_2e_i_2e_i)), 0))) {
    llvm_cbe_loopLimit_cache16_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _289;   /* for PHI node */
    llvm_cbe_iv6_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next7_2e_i_2e_i_2e_i;   /* for PHI node */
    goto _529;
  } else {
    _316__PHI_TEMPORARY = _289;   /* for PHI node */
    llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = _282;   /* for PHI node */
    llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = _283;   /* for PHI node */
    _317__PHI_TEMPORARY = _280;   /* for PHI node */
    _318__PHI_TEMPORARY = _281;   /* for PHI node */
    llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _275;   /* for PHI node */
    llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert7_2e_i_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe_invert1_2e_i_2e_i_2e_i:
  llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((_199 == llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i)) {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE1_clEv_2e_exit_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert1_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert1_active_2e_i_2e_i_2e_i:
  _298 = *(double*)llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i;
  *(double*)llvm_cbe__27_mi86_2e_sroa_2e_3_2e_0_2e_i_2e_i = (_298 + llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i);
  goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE1_clEv_2e_exit_2e_i_2e_i;

llvm_cbe_invert_2e_preheader_2e_i68_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i);
  llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert1_2e_i_2e_i_2e_i;

llvm_cbe_invert2_2e_i66_2e_i_2e_i:
  llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader_2e_i68_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert2_2e_i67_2e_i_2e_i;
  }

llvm_cbe_incinvert2_2e_i67_2e_i_2e_i:
  _299 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i, -1);
  llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i__PHI_TEMPORARY = _299;   /* for PHI node */
  goto llvm_cbe_invert3_2e_i63_2e_i_2e_i;

llvm_cbe_invert3_2e_i63_2e_i_2e_i:
  llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i__PHI_TEMPORARY;
  _300 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_150_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i)])));
  _301 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_130_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i)])));
  llvm_cbe__27_ipg47_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)_301)[((int64_t)(llvm_sub_u64(llvm_cbe__2e_sroa_2e_148_2e_1_2e_i_2e_i, llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i)))]))))[((int64_t)-8)]));
  if ((_300 == llvm_cbe__27_ipg47_unwrap_2e_i_2e_i_2e_i)) {
    llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert2_2e_i66_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert3_active_2e_i65_2e_i_2e_i;
  }

llvm_cbe_invert3_active_2e_i65_2e_i_2e_i:
  _302 = *(double*)llvm_cbe__27_ipg47_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg47_unwrap_2e_i_2e_i_2e_i = (_302 + (llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i * (((double)(uint64_t)llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i))));
  llvm_cbe__27_de36_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de29_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert2_2e_i66_2e_i_2e_i;

llvm_cbe_invert_2e_loopexit5_2e_i_2e_i_2e_i:
  _303 = _306 * llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i;
  llvm_cbe__27_de37_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _303;   /* for PHI node */
  llvm_cbe__27_de29_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _307;   /* for PHI node */
  llvm_cbe_iv_27_ac_2e_1_2e_i64_2e_i_2e_i__PHI_TEMPORARY = _276;   /* for PHI node */
  goto llvm_cbe_invert3_2e_i63_2e_i_2e_i;

llvm_cbe_invert4_2e_i61_2e_i_2e_i:
  llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_fcmp_uno(llvm_cbe__2e_sroa_2e_132_2e_1_2e_i_2e_i, 0))) {
    llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i62_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i_2e_i62_2e_i_2e_i:
  _304 = *(double*)llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i;
  if ((llvm_fcmp_uno(_304, 0))) {
    llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert3_2e_i_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert_2e_i_2e_i_2e_i_2e_i:
  llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_pre174_2e_i_2e_i_2e_i = *(double*)llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i;
  llvm_cbe__unwrap63_2e_i_2e_i_2e_i = llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i * llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i;
  _305 = (llvm_select_f64((llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i), llvm_cbe__2e_pre174_2e_i_2e_i_2e_i, (llvm_cbe__2e_pre174_2e_i_2e_i_2e_i + llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i))) / llvm_cbe__unwrap63_2e_i_2e_i_2e_i;
  _306 = (_305 * (1 - llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i)) / llvm_cbe__unwrap63_2e_i_2e_i_2e_i;
  _307 = (_305 + llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i) + (_306 * llvm_cbe__2e_sroa_2e_152_2e_1_2e_i_2e_i);
  _308 = memset(llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i, 0, 16);
  if ((((int64_t)_276) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto llvm_cbe_invert_2e_loopexit5_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe__27_de29_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _307;   /* for PHI node */
    goto llvm_cbe_invert1_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert1_2e_i_2e_i_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_136_2e_1_2e_i_2e_i);
  llvm_cbe__27_de5_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert_2e_i_2e_i_2e_i_2e_i;

llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_i:
  llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_invert1_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert2_active_2e_i_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert2_active_2e_i_2e_i_2e_i_2e_i:
  llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_i_2e_i = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i)[((int64_t)8)]));
  _309 = *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_i_2e_i = (_309 + llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i);
  goto llvm_cbe_invert1_2e_i_2e_i_2e_i_2e_i;

llvm_cbe_invert3_2e_i_2e_i_2e_i_2e_i:
  _310 = *(double*)llvm_cbe__2e_sroa_2e_134_2e_1_2e_i_2e_i;
  llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i = (((int64_t)((llvm_cbe__unwrap17_2e_i_2e_i_2e_i_2e_i__BITCAST_TEMPORARY.Double = _304, llvm_cbe__unwrap17_2e_i_2e_i_2e_i_2e_i__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0))) | ((llvm_fcmp_une(_304, 0)) | (llvm_fcmp_une(_304, _310)));
  _311 = llvm_select_f64((llvm_fcmp_ogt(_304, (llvm_select_f64(llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i, _310, _304)))), 0, llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i);
  _312 = llvm_select_f64(llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i, _311, 0);
  _313 = (llvm_select_f64(llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i, 0, _311)) + (llvm_select_f64((llvm_fcmp_ogt(_304, (llvm_select_f64(llvm_cbe__unwrap19_2e_i_2e_i_2e_i_2e_i, _310, _304)))), llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i, 0));
  llvm_cbe__27_de6_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _313;   /* for PHI node */
  llvm_cbe__27_de8_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _312;   /* for PHI node */
  goto llvm_cbe_invert2_2e_i_2e_i_2e_i_2e_i;

llvm_cbe_invert6_2e_i70_2e_i_2e_i:
   /*tail*/ free(_325);
  _314 = llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i - llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i;
   /*tail*/ free(llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i);
  llvm_cbe__27_de58_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _326;   /* for PHI node */
  llvm_cbe__27_de29_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _314;   /* for PHI node */
  goto llvm_cbe_invert4_2e_i61_2e_i_2e_i;

llvm_cbe_invert_2e_loopexit2_2e_i_2e_i_2e_i:
  _315 = *(uint64_t*)(((&((uint64_t*)_316)[((int64_t)llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _340__PHI_TEMPORARY = _316;   /* for PHI node */
  llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _321;   /* for PHI node */
  llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _323;   /* for PHI node */
  llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _324;   /* for PHI node */
  llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = _322;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _315;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert12_2e_i_2e_i_2e_i;

llvm_cbe_invert7_2e_i_2e_i_2e_i:
  _316 = _316__PHI_TEMPORARY;
  llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i = llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i = llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _317 = _317__PHI_TEMPORARY;
  _318 = _318__PHI_TEMPORARY;
  llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i = llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _319 = (-(llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i)) / llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  _320 = (_319 * (-(llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i))) / llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i;
  _321 = (_320 * _318) + llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i;
  _322 = llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i + (_319 * _317);
  _323 = llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i - (llvm_select_f64((((int64_t)_278) > ((int64_t)UINT64_C(18446744073709551615))), (_320 * llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i), 0));
  _324 = (llvm_select_f64((((int64_t)_278) > ((int64_t)UINT64_C(18446744073709551615))), (_319 * llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i), 0)) + llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i;
  if ((((int64_t)_278) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto llvm_cbe_invert_2e_loopexit2_2e_i_2e_i_2e_i;
  } else {
    _325__PHI_TEMPORARY = _316;   /* for PHI node */
    llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _321;   /* for PHI node */
    llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _323;   /* for PHI node */
    llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _324;   /* for PHI node */
    llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i__PHI_TEMPORARY = _322;   /* for PHI node */
    llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert8_2e_i69_2e_i_2e_i;
  }

llvm_cbe_invert8_2e_i69_2e_i_2e_i:
  _325 = _325__PHI_TEMPORARY;
  llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i = llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _326 = (llvm_select_f64((llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i == UINT64_C(0)), llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i, 0)) + llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i;
  if ((llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert6_2e_i70_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert8_2e_i_2e_i_2e_i;
  }

llvm_cbe_incinvert8_2e_i_2e_i_2e_i:
  _327 = llvm_add_u64(llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i, -1);
  llvm_cbe__2e_pre_2e_i_2e_i_2e_i = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_158_2e_1_2e_i_2e_i)[((int64_t)_327)])));
  llvm_cbe__2e_pre173_2e_i_2e_i_2e_i = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_160_2e_1_2e_i_2e_i)[((int64_t)_327)])));
  llvm_cbe__2e_pre175_2e_i_2e_i_2e_i = llvm_cbe__2e_pre_2e_i_2e_i_2e_i * _279;
  llvm_cbe__2e_pre177_2e_i_2e_i_2e_i = (llvm_cbe__2e_sroa_2e_142_2e_1_2e_i_2e_i * llvm_cbe__2e_pre173_2e_i_2e_i_2e_i) + -1;
  _316__PHI_TEMPORARY = _325;   /* for PHI node */
  llvm_cbe__unwrap85_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_pre177_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__unwrap79_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_pre175_2e_i_2e_i_2e_i;   /* for PHI node */
  _317__PHI_TEMPORARY = llvm_cbe__2e_pre173_2e_i_2e_i_2e_i;   /* for PHI node */
  _318__PHI_TEMPORARY = llvm_cbe__2e_pre_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de58_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _326;   /* for PHI node */
  llvm_cbe__27_de70_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de72_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de90_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de91_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de29_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _327;   /* for PHI node */
  goto llvm_cbe_invert7_2e_i_2e_i_2e_i;

llvm_cbe_invert9_2e_i_2e_i_2e_i:
  _328 = llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i - llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i;
  llvm_cbe_forfree131_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree131_2e_i_2e_i_2e_i);
  llvm_cbe_forfree160_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree160_2e_i_2e_i_2e_i);
  llvm_cbe_forfree165_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree165_2e_i_2e_i_2e_i);
  llvm_cbe_forfree177_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_168_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree177_2e_i_2e_i_2e_i);
  _325__PHI_TEMPORARY = _329;   /* for PHI node */
  llvm_cbe__27_de58_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de70_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de73_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _328;   /* for PHI node */
  llvm_cbe__27_de90_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de91_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de29_2e_6_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert8_2e_i69_2e_i_2e_i;

llvm_cbe_invert10_2e_i_2e_i_2e_i:
  _329 = _329__PHI_TEMPORARY;
  llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i = llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert9_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert10_2e_i_2e_i_2e_i;
  }

llvm_cbe_incinvert10_2e_i_2e_i_2e_i:
  _330 = llvm_add_u64(llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i, -1);
  _340__PHI_TEMPORARY = _329;   /* for PHI node */
  llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _330;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert12_2e_i_2e_i_2e_i;

llvm_cbe_invert11_2e_i_2e_i_2e_i:
  _331 = _331__PHI_TEMPORARY;
  llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i = llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i = llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i = llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _332 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i)])));
  _333 =  /*tail*/ exp((llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i * (-(_332))));
  _334 = ((llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i * llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i) * _333) + llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i;
  _335 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_164_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i)])));
  _336 = *(void**)(((&((void**)_335)[((int64_t)llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i)])));
  _337 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_138_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i)])));
  _338 = *(void**)(((&((void**)_337)[((int64_t)llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i)])));
  llvm_cbe__27_ipg119_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)_338)[((int64_t)llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i)]))))[((int64_t)-8)]));
  if ((_336 == llvm_cbe__27_ipg119_unwrap_2e_i_2e_i_2e_i)) {
    _329__PHI_TEMPORARY = _331;   /* for PHI node */
    llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _334;   /* for PHI node */
    llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert10_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert11_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert11_active_2e_i_2e_i_2e_i:
  _339 = *(double*)llvm_cbe__27_ipg119_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg119_unwrap_2e_i_2e_i_2e_i = (_339 + llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i);
  _329__PHI_TEMPORARY = _331;   /* for PHI node */
  llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _334;   /* for PHI node */
  llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert10_2e_i_2e_i_2e_i;

llvm_cbe_invert12_2e_i_2e_i_2e_i:
  _340 = _340__PHI_TEMPORARY;
  llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i = llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__unwrap140_2e_i_2e_i_2e_i = ((double)(uint64_t)llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i);
  _341 = (llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i * llvm_cbe__unwrap140_2e_i_2e_i_2e_i) + llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i;
  _342 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_162_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i)])));
  _343 =  /*tail*/ exp((llvm_cbe__unwrap140_2e_i_2e_i_2e_i * (-(_342))));
  _344 = _341 * _343;
  _345 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_166_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i)])));
  _346 = *(double*)(((&((double*)_345)[((int64_t)llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i)])));
  _347 = _346 * _341;
  llvm_cbe__2e_pre178_2e_i_2e_i_2e_i = llvm_sub_u64(llvm_cbe__2e_sroa_2e_156_2e_1_2e_i_2e_i, llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i);
  _331__PHI_TEMPORARY = _340;   /* for PHI node */
  llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_pre178_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__unwrap140_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de58_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de70_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de73_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de96_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de91_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de90_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = _347;   /* for PHI node */
  llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = _344;   /* for PHI node */
  llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de29_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_27_ac_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert11_2e_i_2e_i_2e_i;

llvm_cbe_invert_2e_loopexit_2e_i_2e_i_2e_i:
  *(uint64_t*)(((&((uint64_t*)_289)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)]))) = llvm_cbe_iv8_2e_i_2e_i_2e_i;
  _329__PHI_TEMPORARY = _289;   /* for PHI node */
  llvm_cbe__27_de58_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de70_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de73_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de96_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de99_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de100_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de29_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert10_2e_i_2e_i_2e_i;

llvm_cbe_invert_2e_loopexit1_2e_i_2e_i_2e_i:
  *(uint64_t*)(((&((uint64_t*)_289)[((int64_t)llvm_cbe_iv6_2e_i_2e_i_2e_i)]))) = llvm_cbe_iv8_2e_i_2e_i_2e_i;
  _331__PHI_TEMPORARY = _289;   /* for PHI node */
  llvm_cbe__unwrap125_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = _292;   /* for PHI node */
  llvm_cbe__unwrap107_2e_pre_2d_phi_2e_i_2e_i_2e_i__PHI_TEMPORARY = _293;   /* for PHI node */
  llvm_cbe__27_de58_2e_5_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de70_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de73_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de96_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de99_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de100_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de102_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de110_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de29_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv6_27_ac_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv6_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert11_2e_i_2e_i_2e_i;

llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE1_clEv_2e_exit_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_126_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_128_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert16_2e_i_2e_i;

llvm_cbe_invert19_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_190_2e_1_2e_i_2e_i) {
    goto _535;
  } else {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEv_2e_exit_2e_i_2e_i;
  }

_535:
  if ((((int64_t)llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i76_2e_i_2e_i;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i76_2e_i_2e_i:
  llvm_cbe_smax_2e_i_2e_i_2e_i =  /*tail*/ llvm_OC_smax_OC_i64(llvm_cbe__2e_sroa_2e_192_2e_1_2e_i_2e_i, 0);
  if ((((uint64_t)llvm_cbe_smax_2e_i_2e_i_2e_i) > ((uint64_t)(llvm_add_u64(llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i, -1))))) {
    goto llvm_cbe_invert7_2e_i77_2e_i_2e_i;
  } else {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEv_2e_exit_2e_i_2e_i;
  }

llvm_cbe__2e_loopexit_2e_i_2e_i_2e_i:
  if ((llvm_select_llvm_cbe_bool((llvm_select_llvm_cbe_bool((llvm_cbe__2e_sroa_2e_178_2e_1_2e_i_2e_i != UINT64_C(0)), llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i, 0)), (llvm_fcmp_oeq(llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i, 0)), 0))) {
    goto llvm_cbe_cdce_2e_call179_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert5_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert7_2e_i77_2e_i_2e_i:
  if ((llvm_select_llvm_cbe_bool(llvm_cbe__2e_sroa_2e_180_2e_1_2e_i_2e_i, (llvm_fcmp_oeq(llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i, 0)), 0))) {
    goto llvm_cbe_cdce_2e_call179_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert5_2e_i_2e_i_2e_i;
  }

llvm_cbe_cdce_2e_call179_2e_i_2e_i:
  if ((llvm_fcmp_ugt(llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i, 0))) {
    goto llvm_cbe_invert5_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_cdce_2e_call5;
  }

llvm_cbe_cdce_2e_call5:
  _348 =  /*tail*/ log(llvm_cbe__2e_sroa_2e_184_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert5_2e_i_2e_i_2e_i;

llvm_cbe_invert5_2e_i_2e_i_2e_i:
  *(double*)llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i = 0;
  goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEv_2e_exit_2e_i_2e_i;

llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEv_2e_exit_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_172_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_174_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_176_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert18_2e_i_2e_i;

llvm_cbe_invert20_2e_i_2e_i:
  if ((llvm_select_llvm_cbe_bool((llvm_cbe__2e_sroa_2e_206_2e_1_2e_i_2e_i ^ 1), 1, llvm_cbe__2e_sroa_2e_208_2e_1_2e_i_2e_i))) {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE5_clEv_2e_exit_2e_i_2e_i;
  } else {
    goto _536;
  }

_536:
  if (llvm_cbe__2e_sroa_2e_216_2e_1_2e_i_2e_i) {
    goto llvm_cbe_invert4_2e_i84_2e_i_2e_i;
  } else {
    llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert3_2e_i78_2e_i_2e_i;
  }

llvm_cbe_invert3_2e_i78_2e_i_2e_i:
  llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _349 =  /*tail*/ exp(llvm_cbe__2e_sroa_2e_214_2e_1_2e_i_2e_i);
  _350 = _349 * llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i;
  llvm_cbe__27_ipg25_unwrap_2e_i80_2e_i_2e_i = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_196_2e_1_2e_i_2e_i)[((int64_t)8)]));
  if ((llvm_cbe__2e_sroa_2e_210_2e_1_2e_i_2e_i == llvm_cbe__27_ipg25_unwrap_2e_i80_2e_i_2e_i)) {
    goto llvm_cbe_invert3_amerge_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert3_active_2e_i82_2e_i_2e_i;
  }

llvm_cbe_invert3_active_2e_i82_2e_i_2e_i:
  _351 = *(double*)llvm_cbe__27_ipg25_unwrap_2e_i80_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg25_unwrap_2e_i80_2e_i_2e_i = (_351 + _350);
  goto llvm_cbe_invert3_amerge_2e_i_2e_i_2e_i;

llvm_cbe_invert3_amerge_2e_i_2e_i_2e_i:
  if ((_191 == llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i)) {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE5_clEv_2e_exit_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert3_amerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert3_amerge_active_2e_i_2e_i_2e_i:
  _352 = *(double*)llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i;
  *(double*)llvm_cbe__27_mi91_2e_sroa_2e_3_2e_0_2e_i_2e_i = (_352 - (_350 * llvm_cbe__2e_sroa_2e_212_2e_1_2e_i_2e_i));
  goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE5_clEv_2e_exit_2e_i_2e_i;

llvm_cbe_invert4_2e_i84_2e_i_2e_i:
  _353 = *(double*)llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i;
   /*tail*/ free(llvm_cbe__2e_sroa_2e_198_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_200_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_202_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_204_2e_1_2e_i_2e_i);
  llvm_cbe__27_de_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _353;   /* for PHI node */
  goto llvm_cbe_invert3_2e_i78_2e_i_2e_i;

llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE5_clEv_2e_exit_2e_i_2e_i:
  *(double*)llvm_cbe__27_mi49_2e_i_2e_i = 0;
  goto llvm_cbe_invert19_2e_i_2e_i;

llvm_cbe_invert22_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_234_2e_1_2e_i_2e_i) {
    goto _537;
  } else {
    goto llvm_cbe_invert20_2e_i_2e_i;
  }

_537:
  if ((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i))) {
    _356__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _538;
  } else {
    goto _539;
  }

_539:
  _354 = llvm_sub_u64(llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i, llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i);
  if ((((uint64_t)_354) > ((uint64_t)UINT64_C(9223372036854775806)))) {
    goto llvm_cbe_invert20_2e_i_2e_i;
  } else {
    goto _540;
  }

_540:
  _355 = llvm_add_u64(_354, 1);
  _356__PHI_TEMPORARY = _355;   /* for PHI node */
  goto _538;

_538:
  _356 = _356__PHI_TEMPORARY;
  _357 = llvm_add_u64(_356, llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i);
  if ((((uint64_t)_357) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    goto llvm_cbe_invert20_2e_i_2e_i;
  } else {
    goto _541;
  }

_541:
  _358 = llvm_select_ptr((_357 == UINT64_C(0)), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i);
  _359 = llvm_select_ptr((_357 == UINT64_C(0)), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i);
  if ((((int64_t)llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit7_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe__2e_preheader284_2e_preheader_2e_i_2e_i_2e_i;
  }

llvm_cbe__2e_preheader284_2e_preheader_2e_i_2e_i_2e_i:
  _360 = llvm_add_u64(llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i, -1);
  if ((((uint64_t)_357) > ((uint64_t)_360))) {
    llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _360;   /* for PHI node */
    goto llvm_cbe__2e_loopexit7_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i__PHI_TEMPORARY = _357;   /* for PHI node */
    goto llvm_cbe_invert10_2e_i87_2e_i_2e_i;
  }

llvm_cbe__2e_loopexit7_2e_i_2e_i_2e_i:
  llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i = llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((_356 == UINT64_C(0))) {
    goto llvm_cbe_invert11_2e_i109_2e_i_2e_i;
  } else {
    goto _542;
  }

_542:
  _361 = llvm_sub_u64(llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i, llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i);
  _362 = llvm_add_u64(llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i, -2);
  _363 = (((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i)) | (((uint64_t)_361) > ((uint64_t)UINT64_C(9223372036854775806)));
  llvm_cbe__2e_not281_2e_i_2e_i_2e_i = ((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i)) | (((uint64_t)_361) < ((uint64_t)UINT64_C(9223372036854775807)))) ^ 1;
  llvm_cbe_invariant_2e_op_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i, -1);
  llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_invariant_2e_op_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv8_2e_i96_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _543;

  do {     /* Syntactic loop '' to make GCC happy */
_543:
  llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i = llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i = llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_2e_i96_2e_i_2e_i = llvm_cbe_iv8_2e_i96_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv8_2e_i96_2e_i_2e_i, 1);
  _364 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i);
  if ((((llvm_cbe_iv8_2e_i96_2e_i_2e_i & 1) == UINT64_C(0)) & (((uint64_t)_364) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i_2e_i115_2e_i_2e_i;
  } else {
    _367__PHI_TEMPORARY = llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i98_2e_i_2e_i;
  }

llvm_cbe_grow_2e_i_2e_i115_2e_i_2e_i:
  _365 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i, 1);
  _366 =  /*tail*/ realloc(llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i, (8 << (llvm_sub_u64(64, _365))));
  _367__PHI_TEMPORARY = _366;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i98_2e_i_2e_i;

llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i98_2e_i_2e_i:
  _367 = _367__PHI_TEMPORARY;
  if ((llvm_select_llvm_cbe_bool(llvm_cbe__2e_not281_2e_i_2e_i_2e_i, 1, ((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i)) | (((int64_t)_361) < ((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)))))) {
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i_2e_loopexit;
  } else {
    goto _544;
  }

_544:
  _368 = llvm_add_u64(llvm_cbe_iv8_2e_i96_2e_i_2e_i, llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i);
  _369 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)])));
  if (_369) {
    goto _545;
  } else {
    goto _546;
  }

_546:
  if (_363) {
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i_2e_loopexit;
  } else {
    goto _547;
  }

_547:
  _370 = llvm_add_u64(_362, llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i);
  if (((((int64_t)_370) < ((int64_t)UINT64_C(1))) | (((int64_t)_370) > ((int64_t)_357)))) {
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i_2e_loopexit;
  } else {
    goto _548;
  }

_548:
  _375 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)])));
  if (((llvm_fcmp_ogt(_375, 709)) | (llvm_fcmp_olt(_375, -745)))) {
    goto llvm_cbe_cdce_2e_call7;
  } else {
    goto llvm_cbe_cdce_2e_end_2e_i100_2e_i_2e_i;
  }

llvm_cbe_cdce_2e_call7:
  _376 =  /*tail*/ exp(_375);
  goto llvm_cbe_cdce_2e_end_2e_i100_2e_i_2e_i;

llvm_cbe_cdce_2e_end_2e_i100_2e_i_2e_i:
  _377 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)])));
  if (_377) {
    goto _549;
  } else {
    _404__PHI_TEMPORARY = _367;   /* for PHI node */
    llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i96_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert26_2e_i_2e_i_2e_i;
  }

_545:
  if (_363) {
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i_2e_loopexit;
  } else {
    goto _550;
  }

_550:
  _371 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)])));
  _372 = llvm_add_u64(_371, -1);
  _373 =  /*tail*/ llvm_OC_smin_OC_i64((llvm_add_u64(llvm_cbe_iv8_2e_i96_2e_i_2e_i, llvm_cbe_invariant_2e_op_2e_i_2e_i_2e_i)), _372);
  if ((((int64_t)_373) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_i111_2e_i_2e_i;
  } else {
    goto _549;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_i111_2e_i_2e_i:
  llvm_cbe_smin_2e_i_2e_i_2e_i =  /*tail*/ llvm_OC_smin_OC_i64(llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i, _372);
  _374 = llvm_add_u64(llvm_cbe_smin_2e_i_2e_i_2e_i, -1);
  llvm_cbe_iv10_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_preheader_2e_i112_2e_i_2e_i;

  do {     /* Syntactic loop '.preheader.i112.i.i' to make GCC happy */
llvm_cbe__2e_preheader_2e_i112_2e_i_2e_i:
  llvm_cbe_iv10_2e_i_2e_i_2e_i = llvm_cbe_iv10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next11_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv10_2e_i_2e_i_2e_i, 1);
  if (((((int64_t)(llvm_sub_u64(llvm_cbe_iv10_2e_i_2e_i_2e_i, _368))) > ((int64_t)UINT64_C(18446744073709551614))) | (((int64_t)llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i) > ((int64_t)_357)))) {
    goto llvm_cbe_invert_2e_loopexit_2e_i114_2e_i_2e_i;
  } else {
    goto _551;
  }

_551:
  if (((((int64_t)(llvm_sub_u64(_371, llvm_cbe_iv_2e_next11_2e_i_2e_i_2e_i))) < ((int64_t)UINT64_C(1))) | (_371 == UINT64_C(9223372036854775808)))) {
    goto llvm_cbe_invert_2e_loopexit_2e_i114_2e_i_2e_i;
  } else {
    goto _552;
  }

_552:
  if ((llvm_cbe_iv_2e_next11_2e_i_2e_i_2e_i == _373)) {
    goto llvm_cbe__2e_loopexit1_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_iv10_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next11_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i112_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop '.preheader.i112.i.i' */
llvm_cbe__2e_loopexit1_2e_i_2e_i_2e_i:
  *(uint64_t*)(((&((uint64_t*)_367)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)]))) = _374;
  goto _549;

_549:
  if (((((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i) >= ((int64_t)_356)) | (((int64_t)(llvm_add_u64(llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i, llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i))) < ((int64_t)UINT64_C(1))))) {
    _422__PHI_TEMPORARY = _367;   /* for PHI node */
    llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i96_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert29_2e_i_2e_i_2e_i;
  } else {
    goto _553;
  }

_553:
  llvm_cbe_indvars_2e_iv_2e_next_2e_i_2e_i_2e_i = llvm_add_u64(llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i, 1);
  if ((llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i == _356)) {
    _381__PHI_TEMPORARY = _367;   /* for PHI node */
    llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i96_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert13_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe_indvars_2e_iv_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_indvars_2e_iv_2e_next_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_loopLimit_cache35_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _367;   /* for PHI node */
    llvm_cbe_iv8_2e_i96_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next9_2e_i97_2e_i_2e_i;   /* for PHI node */
    goto _543;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe_invert6_2e_i94_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_226_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_228_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert20_2e_i_2e_i;

llvm_cbe_invert7_2e_i92_2e_i_2e_i:
  if ((llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i == (llvm_select_u64((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i)), 0, (llvm_add_u64(llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i, (llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i ^ -1))))))) {
    goto llvm_cbe_invert20_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert6_2e_i94_2e_i_2e_i;
  }

llvm_cbe_invert9_2e_i90_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i__PHI_TEMPORARY;
  if (((llvm_select_ptr((llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i == (llvm_select_u64((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i)), 0, (llvm_add_u64(llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i, (llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i ^ -1)))))), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i)) == _358)) {
    llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert9_phimerge_phimerge_amerge_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert9_phimerge_phimerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert9_phimerge_phimerge_active_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg67_unwrap_2e_i_2e_i_2e_i = ((&((double*)_358)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i)]));
  _378 = *(double*)llvm_cbe__27_ipg67_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg67_unwrap_2e_i_2e_i_2e_i = 0;
  llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _378;   /* for PHI node */
  goto llvm_cbe_invert9_phimerge_phimerge_amerge_2e_i_2e_i_2e_i;

llvm_cbe_invert9_phimerge_phimerge_amerge_2e_i_2e_i_2e_i:
  llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_ipg86_unwrap_2e_i_2e_i_2e_i = ((&((double*)llvm_cbe__2e_sroa_2e_230_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i)]));
  if (((((&((uint8_t*)(((&((double*)llvm_cbe__2e_sroa_2e_242_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i)]))))[((int64_t)8)]))) == llvm_cbe__27_ipg86_unwrap_2e_i_2e_i_2e_i)) {
    llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert10_2e_i87_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert9_phimerge_phimerge_amerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert9_phimerge_phimerge_amerge_active_2e_i_2e_i_2e_i:
  _379 = *(double*)llvm_cbe__27_ipg86_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg86_unwrap_2e_i_2e_i_2e_i = (_379 + llvm_cbe__27_de_2e_1_2e_i_2e_i_2e_i);
  llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert10_2e_i87_2e_i_2e_i;

llvm_cbe_invert10_2e_i87_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert7_2e_i92_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert10_2e_i89_2e_i_2e_i;
  }

llvm_cbe_incinvert10_2e_i89_2e_i_2e_i:
  _380 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_1_2e_i88_2e_i_2e_i, -1);
  llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i__PHI_TEMPORARY = _380;   /* for PHI node */
  goto llvm_cbe_invert9_2e_i90_2e_i_2e_i;

llvm_cbe_invert11_2e_i109_2e_i_2e_i:
  if ((((int64_t)llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe_invert7_2e_i92_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_0_2e_i91_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_loopLimit_cache_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert9_2e_i90_2e_i_2e_i;
  }

llvm_cbe_invert12_2e_i108_2e_i_2e_i:
   /*tail*/ free(_383);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_262_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert11_2e_i109_2e_i_2e_i;

llvm_cbe_invert13_2e_i_2e_i_2e_i:
  _381 = _381__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i__PHI_TEMPORARY;
  if (((llvm_select_ptr((llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i == (llvm_select_u64((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i)), 0, (llvm_add_u64(llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i, (llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i ^ -1)))))), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_224_2e_1_2e_i_2e_i)) == _358)) {
    _422__PHI_TEMPORARY = _381;   /* for PHI node */
    llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert29_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert13_phimerge_phimerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert13_phimerge_phimerge_active_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg101_unwrap_2e_i_2e_i_2e_i = ((&((double*)(((&((double*)_358)[((int64_t)llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i)]))))[((int64_t)llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i)]));
  _382 = *(double*)llvm_cbe__27_ipg101_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg101_unwrap_2e_i_2e_i_2e_i = 0;
  _422__PHI_TEMPORARY = _381;   /* for PHI node */
  llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _382;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert29_2e_i_2e_i_2e_i;

llvm_cbe_invert14_2e_i_2e_i_2e_i_2e_loopexit:
  _383__PHI_TEMPORARY = _367;   /* for PHI node */
  llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i96_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert14_2e_i_2e_i_2e_i;

llvm_cbe_invert14_2e_i_2e_i_2e_i:
  _383 = _383__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert12_2e_i108_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert14_2e_i_2e_i_2e_i;
  }

llvm_cbe_incinvert14_2e_i_2e_i_2e_i:
  _384 = llvm_add_u64(llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i, -1);
  _381__PHI_TEMPORARY = _383;   /* for PHI node */
  llvm_cbe__27_de125_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de221_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de226_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_0_2e_i102_2e_i_2e_i__PHI_TEMPORARY = _384;   /* for PHI node */
  goto llvm_cbe_invert13_2e_i_2e_i_2e_i;

llvm_cbe_invert16_2e_sink_2e_split_2e_i_2e_i_2e_i:
  _385 = _385__PHI_TEMPORARY;
  llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i = llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i = llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _386 = *(double*)llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i = (_386 + llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i);
  _383__PHI_TEMPORARY = _385;   /* for PHI node */
  llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert14_2e_i_2e_i_2e_i;

llvm_cbe_invert22_2e_i_2e_i_2e_i:
  _387 = _387__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((_199 == llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i)) {
    _383__PHI_TEMPORARY = _387;   /* for PHI node */
    llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i;
  } else {
    _385__PHI_TEMPORARY = _387;   /* for PHI node */
    llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi87_2e_sroa_2e_8_2e_0_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert16_2e_sink_2e_split_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert_2e_preheader_2e_i107_2e_i_2e_i:
  llvm_cbe_forfree168_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree168_2e_i_2e_i_2e_i);
  llvm_cbe_forfree316_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree316_2e_i_2e_i_2e_i);
  llvm_cbe_forfree321_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree321_2e_i_2e_i_2e_i);
  llvm_cbe_forfree326_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i)])));
   /*tail*/ free(llvm_cbe_forfree326_2e_i_2e_i_2e_i);
  _387__PHI_TEMPORARY = _388;   /* for PHI node */
  llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert22_2e_i_2e_i_2e_i;

llvm_cbe_invert23_2e_i_2e_i_2e_i:
  _388 = _388__PHI_TEMPORARY;
  llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i = llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i = llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert_2e_preheader_2e_i107_2e_i_2e_i;
  } else {
    goto llvm_cbe_incinvert23_2e_i_2e_i_2e_i;
  }

llvm_cbe_incinvert23_2e_i_2e_i_2e_i:
  _389 = llvm_add_u64(llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i, -1);
  llvm_cbe__2e_pre_2e_i106_2e_i_2e_i = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i)])));
  _390__PHI_TEMPORARY = _388;   /* for PHI node */
  _391__PHI_TEMPORARY = llvm_cbe__2e_pre_2e_i106_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _389;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert25_2e_i_2e_i_2e_i;

llvm_cbe_invert25_2e_i_2e_i_2e_i:
  _390 = _390__PHI_TEMPORARY;
  _391 = _391__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i = llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _392 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_256_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i)])));
  _393 = *(double*)(((&((double*)_392)[((int64_t)llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _394 = _393 * llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i;
  _395 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_254_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i)])));
  _396 = *(void**)(((&((void**)_395)[((int64_t)llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _397 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_232_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i)])));
  _398 = *(void**)(((&((void**)_397)[((int64_t)llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  llvm_cbe_iv_2e_next11_unwrap_2e_neg297_2e_i_2e_i_2e_i = llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i ^ -1;
  llvm_cbe__27_ipg154_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)(((&((double*)_398)[((int64_t)_391)]))))[((int64_t)llvm_cbe_iv_2e_next11_unwrap_2e_neg297_2e_i_2e_i_2e_i)]))))[((int64_t)-8)]));
  if ((_396 == llvm_cbe__27_ipg154_unwrap_2e_i_2e_i_2e_i)) {
    goto llvm_cbe_invert25_amerge_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert25_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert25_active_2e_i_2e_i_2e_i:
  _399 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_252_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i)])));
  _400 = *(double*)(((&((double*)_399)[((int64_t)llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i)])));
  _401 = *(double*)llvm_cbe__27_ipg154_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg154_unwrap_2e_i_2e_i_2e_i = (_401 + (_400 * llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i));
  goto llvm_cbe_invert25_amerge_2e_i_2e_i_2e_i;

llvm_cbe_invert25_amerge_2e_i_2e_i_2e_i:
  _402 = llvm_select_ptr((llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i == (llvm_select_u64((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i)), 0, (llvm_add_u64(llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i, (llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i ^ -1)))))), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i);
  if ((_359 == _402)) {
    _388__PHI_TEMPORARY = _390;   /* for PHI node */
    llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert23_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert25_amerge_phimerge_phimerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert25_amerge_phimerge_phimerge_active_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg188_unwrap_2e_i_2e_i_2e_i = ((&((double*)(((&((double*)(((&((double*)(((&((uint8_t*)_402)[((int64_t)-8)]))))[((int64_t)llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i)]))))[((int64_t)llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i)]))))[((int64_t)llvm_cbe_iv_2e_next11_unwrap_2e_neg297_2e_i_2e_i_2e_i)]));
  _403 = *(double*)llvm_cbe__27_ipg188_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg188_unwrap_2e_i_2e_i_2e_i = (_403 + _394);
  _388__PHI_TEMPORARY = _390;   /* for PHI node */
  llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert23_2e_i_2e_i_2e_i;

llvm_cbe_invert26_2e_i_2e_i_2e_i:
  _404 = _404__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i = llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i = llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i = llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _405 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i)])));
  _406 =  /*tail*/ exp(_405);
  _407 = _406 * llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i;
  _408 = llvm_select_ptr((llvm_cbe__2e_sroa_2e_240_2e_1_2e_i_2e_i == (llvm_select_u64((((int64_t)llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i) < ((int64_t)llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i)), 0, (llvm_add_u64(llvm_cbe__2e_sroa_2e_238_2e_1_2e_i_2e_i, (llvm_cbe__2e_sroa_2e_236_2e_1_2e_i_2e_i ^ -1)))))), ((void*)/*NULL*/0), llvm_cbe__2e_sroa_2e_222_2e_1_2e_i_2e_i);
  if ((_359 == _408)) {
    goto llvm_cbe_invert26_phimerge_phimerge_amerge_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert26_phimerge_phimerge_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert26_phimerge_phimerge_active_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg214_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)(((&((double*)(((&((uint8_t*)_408)[((int64_t)-8)]))))[((int64_t)llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i)]))))[((int64_t)llvm_cbe__2e_sroa_2e_244_2e_1_2e_i_2e_i)]))))[((int64_t)-8)]));
  _409 = *(double*)llvm_cbe__27_ipg214_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg214_unwrap_2e_i_2e_i_2e_i = (_409 + llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i);
  goto llvm_cbe_invert26_phimerge_phimerge_amerge_2e_i_2e_i_2e_i;

llvm_cbe_invert26_phimerge_phimerge_amerge_2e_i_2e_i_2e_i:
  if ((_191 == llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i)) {
    _383__PHI_TEMPORARY = _404;   /* for PHI node */
    llvm_cbe__27_de125_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de226_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_2_2e_i101_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert14_2e_i_2e_i_2e_i;
  } else {
    _385__PHI_TEMPORARY = _404;   /* for PHI node */
    llvm_cbe__27_ipl95_unwrap_2e_sink323_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_mi87_2e_sroa_2e_6_2e_0_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de120_2e_7_2e_sink_2e_i_2e_i_2e_i__PHI_TEMPORARY = _407;   /* for PHI node */
    llvm_cbe__27_de125_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de221_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de226_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_3_2e_ph_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert16_2e_sink_2e_split_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert27_2e_i_2e_i_2e_i:
  _410 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_258_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _411 =  /*tail*/ exp(_410);
  _412 = _411 * _425;
  _413 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_260_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _414 = _413 * _425;
  _404__PHI_TEMPORARY = _422;   /* for PHI node */
  llvm_cbe__27_de125_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de193_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = _414;   /* for PHI node */
  llvm_cbe__27_de198_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = _412;   /* for PHI node */
  llvm_cbe__27_de226_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = _424;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_10_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert26_2e_i_2e_i_2e_i;

llvm_cbe_invert_2e_loopexit1_2e_i104_2e_i_2e_i:
  _415 = *(uint64_t*)(((&((uint64_t*)_422)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _390__PHI_TEMPORARY = _422;   /* for PHI node */
  _391__PHI_TEMPORARY = _419;   /* for PHI node */
  llvm_cbe__27_de125_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = _421;   /* for PHI node */
  llvm_cbe__27_de221_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = _425;   /* for PHI node */
  llvm_cbe__27_de120_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = _417;   /* for PHI node */
  llvm_cbe_iv10_27_ac_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = _415;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_9_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert25_2e_i_2e_i_2e_i;

llvm_cbe_invert28_2e_i_2e_i_2e_i:
  _416 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_264_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _417 = _416 * _424;
  _418 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_248_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _419 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_250_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _420 =  /*tail*/ llvm_OC_smin_OC_i64((llvm_add_u64(llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i, llvm_cbe_invariant_2e_op_2e_i_2e_i_2e_i)), (llvm_add_u64(_419, -1)));
  _421 = (llvm_select_f64((((int64_t)_420) > ((int64_t)UINT64_C(0))), (_418 * _424), 0)) + llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i;
  if ((((int64_t)_420) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert_2e_loopexit1_2e_i104_2e_i_2e_i;
  } else {
    _387__PHI_TEMPORARY = _422;   /* for PHI node */
    llvm_cbe__27_de125_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = _421;   /* for PHI node */
    llvm_cbe__27_de221_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = _425;   /* for PHI node */
    llvm_cbe__27_de120_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = _417;   /* for PHI node */
    llvm_cbe_iv8_27_ac_2e_7_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert22_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert29_2e_i_2e_i_2e_i:
  _422 = _422__PHI_TEMPORARY;
  llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de125_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i = llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i__PHI_TEMPORARY;
  _423 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_246_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv8_27_ac_2e_1_2e_i103_2e_i_2e_i)])));
  _424 = (llvm_select_f64(_423, llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i, 0)) + llvm_cbe__27_de226_2e_1_2e_i_2e_i_2e_i;
  _425 = (llvm_select_f64(_423, 0, llvm_cbe__27_de118_2e_1_2e_i_2e_i_2e_i)) + llvm_cbe__27_de221_2e_1_2e_i_2e_i_2e_i;
  if (_423) {
    goto llvm_cbe_invert28_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert27_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert_2e_loopexit_2e_i114_2e_i_2e_i:
  *(uint64_t*)(((&((uint64_t*)_367)[((int64_t)llvm_cbe_iv8_2e_i96_2e_i_2e_i)]))) = llvm_cbe_iv10_2e_i_2e_i_2e_i;
  _388__PHI_TEMPORARY = _367;   /* for PHI node */
  llvm_cbe__27_de124_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de221_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de120_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe_iv10_27_ac_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv10_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe_iv8_27_ac_2e_8_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv8_2e_i96_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert23_2e_i_2e_i_2e_i;

llvm_cbe_invert24_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_280_2e_1_2e_i_2e_i) {
    goto _554;
  } else {
    goto llvm_cbe_invert22_2e_i_2e_i;
  }

_554:
  if ((((uint64_t)(llvm_add_u64(llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i, INT64_C(-2305843009213693952)))) < ((uint64_t)UINT64_C(16140901064495857665)))) {
    goto llvm_cbe_invert22_2e_i_2e_i;
  } else {
    llvm_cbe_iv_2e_i117_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i;
  }

  do {     /* Syntactic loop '.preheader.i' to make GCC happy */
llvm_cbe__2e_preheader_2e_i:
  llvm_cbe_iv_2e_i117_2e_i_2e_i = llvm_cbe_iv_2e_i117_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next_2e_i118_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv_2e_i117_2e_i_2e_i, 1);
  _426 = llvm_add_u64(llvm_cbe_iv_2e_next_2e_i118_2e_i_2e_i, llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i);
  if (((((int64_t)llvm_cbe_iv_2e_i117_2e_i_2e_i) >= ((int64_t)llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i)) | (llvm_select_llvm_cbe_bool((((int64_t)_426) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_426) > ((int64_t)llvm_cbe__2e_sroa_2e_286_2e_1_2e_i_2e_i)))))) {
    goto llvm_cbe_invert6_2e_i128_2e_i_2e_i;
  } else {
    goto _555;
  }

_555:
  if ((llvm_cbe_iv_2e_next_2e_i118_2e_i_2e_i == llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i)) {
    llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert5_2e_i120_2e_i_2e_i;
  } else {
    llvm_cbe_iv_2e_i117_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next_2e_i118_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i;
  }

  } while (1); /* end of syntactic loop '.preheader.i' */
llvm_cbe_invert3_2e_i125_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_272_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_274_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_276_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i);
  goto llvm_cbe_invert22_2e_i_2e_i;

llvm_cbe_invert4_2e_i123_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert3_2e_i125_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert5_2e_i120_2e_i_2e_i;
  }

llvm_cbe_invert5_2e_i120_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv_27_ac_2e_1_2e_in_2e_i_2e_i_2e_i, -1);
  llvm_cbe__27_ipg27_unwrap_2e_i_2e_i_2e_i = ((&((double*)llvm_cbe__2e_sroa_2e_270_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i)]));
  _427 = *(double*)llvm_cbe__27_ipg27_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg27_unwrap_2e_i_2e_i_2e_i = 0;
  _428 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_288_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i)])));
  _429 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_278_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i)])));
  llvm_cbe__27_ipg30_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)(((&((uint8_t*)(((&((double*)_429)[((int64_t)llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i)]))))[((int64_t)8)]))))[((int64_t)llvm_cbe__2e_sroa_2e_284_2e_1_2e_i_2e_i)]))))[((int64_t)-8)]));
  if ((_428 == llvm_cbe__27_ipg30_unwrap_2e_i_2e_i_2e_i)) {
    llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i123_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert5_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert5_active_2e_i_2e_i_2e_i:
  _430 = *(double*)llvm_cbe__27_ipg30_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg30_unwrap_2e_i_2e_i_2e_i = (_430 + _427);
  llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_1_2e_i121_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert4_2e_i123_2e_i_2e_i;

llvm_cbe_invert6_2e_i128_2e_i_2e_i:
  if ((((uint64_t)llvm_cbe__2e_sroa_2e_282_2e_1_2e_i_2e_i) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    goto llvm_cbe_invert22_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_0_2e_i124_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_i117_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i123_2e_i_2e_i;
  }

llvm_cbe_invert26_2e_i_2e_i:
  llvm_cbe__27_de147_2e_0_2e_i_2e_i = llvm_cbe__27_de147_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_invert24_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert26_active_2e_i_2e_i;
  }

llvm_cbe_invert26_active_2e_i_2e_i:
  _431 = *(double*)llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i;
  *(double*)llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i = (_431 + llvm_cbe__27_de147_2e_0_2e_i_2e_i);
  goto llvm_cbe_invert24_2e_i_2e_i;

llvm_cbe_invert28_2e_i_2e_i:
  llvm_cbe__27_de152_2e_0_2e_i_2e_i = llvm_cbe__27_de152_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__unwrap167_2e_i_2e_i = llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_166, 0)), (llvm_fcmp_oeq(llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i, _165)), 0)), 1, _166);
  _432 = (llvm_cbe__27_de152_2e_0_2e_i_2e_i * (_165 - llvm_cbe__2e_sroa_2e_378_2e_1_2e_i_2e_i)) / (llvm_cbe__unwrap167_2e_i_2e_i * llvm_cbe__unwrap167_2e_i_2e_i);
  llvm_cbe__27_de147_2e_0_2e_i_2e_i__PHI_TEMPORARY = _432;   /* for PHI node */
  goto llvm_cbe_invert26_2e_i_2e_i;

llvm_cbe_invert29_2e_i_2e_i:
  llvm_cbe__27_de152_2e_1_2e_i_2e_i = llvm_cbe__27_de152_2e_1_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de171_2e_0_2e_i_2e_i = llvm_cbe__27_de171_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__2e_sroa_2e_376_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i)) {
    llvm_cbe__27_de152_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de152_2e_1_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert28_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert29_active_2e_i_2e_i;
  }

llvm_cbe_invert29_active_2e_i_2e_i:
  llvm_cbe__27_ipg173_unwrap_2e_i_2e_i = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_294_2e_1_2e_i_2e_i)[((int64_t)8)]));
  _433 = *(double*)llvm_cbe__27_ipg173_unwrap_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg173_unwrap_2e_i_2e_i = (_433 + llvm_cbe__27_de171_2e_0_2e_i_2e_i);
  llvm_cbe__27_de152_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de152_2e_1_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert28_2e_i_2e_i;

llvm_cbe_invert31_2e_i_2e_i:
  llvm_cbe__27_de182_2e_0_2e_i_2e_i = llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  if (llvm_cbe__2e_sroa_2e_324_2e_1_2e_i_2e_i) {
    goto _556;
  } else {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEv_2e_exit_2e_i_2e_i;
  }

_556:
  if ((((uint64_t)(llvm_add_u64(llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i, INT64_C(-2305843009213693952)))) < ((uint64_t)UINT64_C(16140901064495857665)))) {
    llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert1_2e_i145_2e_i_2e_i;
  } else {
    llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe_iv_2e_i132_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    _434__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_296_2e_1_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i131_2e_i_2e_i;
  }

  do {     /* Syntactic loop '.preheader.i131.i.i' to make GCC happy */
llvm_cbe__2e_preheader_2e_i131_2e_i_2e_i:
  llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i = llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_2e_i132_2e_i_2e_i = llvm_cbe_iv_2e_i132_2e_i_2e_i__PHI_TEMPORARY;
  _434 = _434__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i = llvm_add_u64(llvm_cbe_iv_2e_i132_2e_i_2e_i, 1);
  _435 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i);
  if ((((llvm_cbe_iv_2e_i132_2e_i_2e_i & 1) == UINT64_C(0)) & (((uint64_t)_435) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i_2e_i153_2e_i_2e_i;
  } else {
    _438__PHI_TEMPORARY = llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i134_2e_i_2e_i;
  }

llvm_cbe_grow_2e_i_2e_i153_2e_i_2e_i:
  _436 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i, 1);
  _437 =  /*tail*/ realloc(llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i, (8 << (llvm_sub_u64(64, _436))));
  _438__PHI_TEMPORARY = _437;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i134_2e_i_2e_i;

llvm_cbe___enzyme_exponentialallocation_2e_exit_2e_i134_2e_i_2e_i:
  _438 = _438__PHI_TEMPORARY;
  *(void**)(((&((void**)_438)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)]))) = _434;
  _439 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  if (_439) {
    goto llvm_cbe_invert19_2e_i_2e_i_2e_i;
  } else {
    goto _557;
  }

_557:
  _440 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  if (_440) {
    goto llvm_cbe_invert19_2e_i_2e_i_2e_i;
  } else {
    goto _558;
  }

_558:
  _441 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  if (_441) {
    goto llvm_cbe_invert19_2e_i_2e_i_2e_i;
  } else {
    goto _559;
  }

_559:
  _442 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  if ((((int64_t)_442) < ((int64_t)UINT64_C(1)))) {
    _443__PHI_TEMPORARY = _434;   /* for PHI node */
    goto _560;
  } else {
    goto _561;
  }

_561:
  llvm_cbe__27_il_phi31_2e_i_2e_i_2e_i = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  _443__PHI_TEMPORARY = llvm_cbe__27_il_phi31_2e_i_2e_i_2e_i;   /* for PHI node */
  goto _560;

_560:
  _443 = _443__PHI_TEMPORARY;
  _444 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i)])));
  if (((llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i != llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i) & ((((uint64_t)llvm_cbe_iv_2e_i132_2e_i_2e_i) < ((uint64_t)llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i)) & _444))) {
    llvm_cbe__cache72_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = _438;   /* for PHI node */
    llvm_cbe_iv_2e_i132_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_next_2e_i133_2e_i_2e_i;   /* for PHI node */
    _434__PHI_TEMPORARY = _443;   /* for PHI node */
    goto llvm_cbe__2e_preheader_2e_i131_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert19_2e_i_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop '.preheader.i131.i.i' */
llvm_cbe_invert1_2e_i145_2e_i_2e_i:
  llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i = llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__2e_sroa_2e_326_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEv_2e_exit_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert1_active_2e_i147_2e_i_2e_i;
  }

llvm_cbe_invert1_active_2e_i147_2e_i_2e_i:
  _445 = *(double*)llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i;
  *(double*)llvm_cbe__2e_sroa_2e_304_2e_1_2e_i_2e_i = (_445 + llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i);
  goto llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEv_2e_exit_2e_i_2e_i;

llvm_cbe_invert3_2e_i143_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_310_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_312_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_314_2e_1_2e_i_2e_i);
   /*tail*/ free(_438);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_318_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_332_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_346_2e_1_2e_i_2e_i);
  llvm_cbe__27_de_2e_0_2e_i146_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert1_2e_i145_2e_i_2e_i;

llvm_cbe_invert19_2e_i_2e_i_2e_i:
  llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_2e_i132_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_remat_enter_2e_i_2e_i_2e_i;

  do {     /* Syntactic loop 'remat_enter.i.i.i' to make GCC happy */
llvm_cbe_remat_enter_2e_i_2e_i_2e_i:
  llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i = llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i__PHI_TEMPORARY;
  _466 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_334_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  if (_466) {
    llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert5_2e_i141_2e_i_2e_i;
  } else {
    goto llvm_cbe_remat__48_2e_i_2e_i_2e_i;
  }

llvm_cbe_remat__48_2e_i_2e_i_2e_i:
  _467 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_338_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  if (_467) {
    llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert5_2e_i141_2e_i_2e_i;
  } else {
    goto llvm_cbe_remat__49_2e_i_2e_i_2e_i;
  }

llvm_cbe_remat__49_2e_i_2e_i_2e_i:
  _468 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_342_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  if (_468) {
    llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert9_2e_i140_2e_i_2e_i;
  } else {
    goto llvm_cbe_remat__50_2e_i_2e_i_2e_i;
  }

llvm_cbe_remat__50_2e_i_2e_i_2e_i:
  _469 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_344_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  _470 = *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)llvm_cbe__2e_sroa_2e_350_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  if (((((uint64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i) < ((uint64_t)llvm_cbe__2e_sroa_2e_330_2e_1_2e_i_2e_i)) & _470)) {
    goto llvm_cbe_remat__56_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert15_2e_i_2e_i_2e_i;
  }

llvm_cbe_remat__56_2e_i_2e_i_2e_i:
  llvm_cbe__27_ipg132_unwrap_2e_i_2e_i_2e_i = ((&((double*)llvm_cbe__2e_sroa_2e_308_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)]));
  _471 = *(double*)llvm_cbe__27_ipg132_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg132_unwrap_2e_i_2e_i_2e_i = 0;
  _472 = *(double*)(((&((double*)llvm_cbe__2e_sroa_2e_348_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  _473 = (_472 * _471) + llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i;
  _474 = _471 * llvm_cbe__2e_sroa_2e_328_2e_1_2e_i_2e_i;
  llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _474;   /* for PHI node */
  llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY = _473;   /* for PHI node */
  goto llvm_cbe_invert15_2e_i_2e_i_2e_i;

llvm_cbe_invert15_2e_i_2e_i_2e_i:
  llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i = llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _464 = (llvm_select_f64((((int64_t)_469) > ((int64_t)UINT64_C(0))), llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i, 0)) + llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i;
  _465 = (llvm_select_f64((_469 == UINT64_C(0)), llvm_cbe__27_de124_2e_3_2e_i_2e_i_2e_i, 0)) + llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i;
  if ((((int64_t)_469) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto llvm_cbe_staging_2e_i_2e_i_2e_i;
  } else {
    llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _464;   /* for PHI node */
    llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _465;   /* for PHI node */
    llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert11_2e_i139_2e_i_2e_i;
  }

llvm_cbe_staging_2e_i_2e_i_2e_i:
  if ((_469 == UINT64_C(0))) {
    goto llvm_cbe_invert13_2e_i152_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert14_2e_i148_2e_i_2e_i;
  }

llvm_cbe_invert14_2e_i148_2e_i_2e_i:
  llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i = *(struct l_unnamed_18*)(((&((struct l_unnamed_18*)llvm_cbe__2e_sroa_2e_320_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  if (((llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i.field0))) {
    goto _562;
  } else {
    llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _465;   /* for PHI node */
    llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert11_2e_i139_2e_i_2e_i;
  }

_562:
  _454 = (llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i.field1);
  if ((llvm_fcmp_olt(_454, 0))) {
    llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert1_2e_i_2e_i151_2e_i_2e_i;
  } else {
    goto _563;
  }

_563:
  if (((llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i.field2))) {
    goto _564;
  } else {
    llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert3_2e_i_2e_i150_2e_i_2e_i;
  }

_564:
  _455 = (llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i.field3);
  _456 = _455 + 1;
  _457 =  /*tail*/ llvm_OC_floor_OC_f64(_456);
  if (((llvm_fcmp_olt(_456, 0)) & (llvm_fcmp_une(_457, _456)))) {
    goto _565;
  } else {
    goto _566;
  }

_565:
  _458 =  /*tail*/ tgamma(_456);
  if ((((int64_t)((_459__BITCAST_TEMPORARY.Double = _458, _459__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe_invert9_2e_thread_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto _566;
  }

_566:
  if (((llvm_cbe_tapeArg116_unwrap_2e_i_2e_i_2e_i.field4))) {
    llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _464;   /* for PHI node */
    goto llvm_cbe_invert4_2e_i_2e_i_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert9_2e_thread_2e_i_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert9_2e_thread_2e_i_2e_i_2e_i_2e_i:
  llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_invert4_2e_i_2e_i_2e_i_2e_i;

llvm_cbe_invert4_2e_i_2e_i_2e_i_2e_i:
  llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _462 = -(llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i);
  _463 = llvm_cbe__27_de22_2e_0_2e_i_2e_i_2e_i_2e_i * _455;
  llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _462;   /* for PHI node */
  llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _463;   /* for PHI node */
  goto llvm_cbe_invert3_2e_i_2e_i150_2e_i_2e_i;

llvm_cbe_invert3_2e_i_2e_i150_2e_i_2e_i:
  llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _461 = (llvm_cbe__27_de20_2e_0_2e_i_2e_i_2e_i_2e_i / _454) + llvm_cbe__27_de13_2e_1_2e_i_2e_i_2e_i_2e_i;
  llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY = _461;   /* for PHI node */
  goto llvm_cbe_invert1_2e_i_2e_i151_2e_i_2e_i;

llvm_cbe_invert1_2e_i_2e_i151_2e_i_2e_i:
  llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i = llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i == llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i)) {
    llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _465;   /* for PHI node */
    llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert11_2e_i139_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert1_active_2e_i_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert1_active_2e_i_2e_i_2e_i_2e_i:
  _460 = *(double*)llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i;
  *(double*)llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i = (_460 + llvm_cbe__27_de13_2e_0_2e_i_2e_i_2e_i_2e_i);
  llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _465;   /* for PHI node */
  llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_invert11_2e_i139_2e_i_2e_i;

llvm_cbe_invert13_2e_i152_2e_i_2e_i:
  _453 = -(_465);
  llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _464;   /* for PHI node */
  llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = _453;   /* for PHI node */
  goto llvm_cbe_invert11_2e_i139_2e_i_2e_i;

llvm_cbe_invert11_2e_i139_2e_i_2e_i:
  llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _451 = *(double*)llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i;
  *(double*)llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i = 0;
  _452 = _451 + llvm_cbe__27_de93_2e_3_2e_i_2e_i_2e_i;
  llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = _452;   /* for PHI node */
  llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_4_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert9_2e_i140_2e_i_2e_i;

llvm_cbe_invert9_2e_i140_2e_i_2e_i:
  llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i = llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i = llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  _447 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_340_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  _448 = *(void**)(((&((void**)llvm_cbe__2e_sroa_2e_316_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  _449 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_sroa_2e_336_2e_1_2e_i_2e_i)[((int64_t)llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i)])));
  llvm_cbe__27_ipg98_unwrap_2e_i_2e_i_2e_i = ((&((uint8_t*)(((&((double*)_448)[((int64_t)_449)]))))[((int64_t)-8)]));
  if ((_447 == llvm_cbe__27_ipg98_unwrap_2e_i_2e_i_2e_i)) {
    llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert5_2e_i141_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert9_active_2e_i_2e_i_2e_i;
  }

llvm_cbe_invert9_active_2e_i_2e_i_2e_i:
  _450 = *(double*)llvm_cbe__27_ipg98_unwrap_2e_i_2e_i_2e_i;
  *(double*)llvm_cbe__27_ipg98_unwrap_2e_i_2e_i_2e_i = (_450 + llvm_cbe__27_de93_2e_2_2e_i_2e_i_2e_i);
  llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_2_2e_i_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_3_2e_i_2e_i_2e_i;   /* for PHI node */
  goto llvm_cbe_invert5_2e_i141_2e_i_2e_i;

llvm_cbe_invert5_2e_i141_2e_i_2e_i:
  llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i = llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i__PHI_TEMPORARY;
  llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i = llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i__PHI_TEMPORARY;
  _446 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i, -1);
  if ((llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i == UINT64_C(0))) {
    goto llvm_cbe_invert3_2e_i143_2e_i_2e_i;
  } else {
    llvm_cbe__27_de120_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de120_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de112_2e_1_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de112_2e_0_2e_i_2e_i_2e_i;   /* for PHI node */
    llvm_cbe__27_de_2e_2_2e_i_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de_2e_1_2e_i142_2e_i_2e_i;   /* for PHI node */
    llvm_cbe_iv_27_ac_2e_0_2e_i138_2e_i_2e_i__PHI_TEMPORARY = _446;   /* for PHI node */
    goto llvm_cbe_remat_enter_2e_i_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop 'remat_enter.i.i.i' */
llvm_cbe_diffe_ZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEv_2e_exit_2e_i_2e_i:
   /*tail*/ free(llvm_cbe__2e_sroa_2e_298_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_300_2e_1_2e_i_2e_i);
   /*tail*/ free(llvm_cbe__2e_sroa_2e_302_2e_1_2e_i_2e_i);
  llvm_cbe__unwrap200_2e_i_2e_i = llvm_select_f64((llvm_select_llvm_cbe_bool((llvm_fcmp_oeq(_167, 0)), (llvm_fcmp_oeq(llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i, llvm_cbe__cache195_2e_0_2e_i_2e_i)), 0)), 1, _167);
  _475 = (llvm_cbe__27_de182_2e_0_2e_i_2e_i * (llvm_cbe__cache195_2e_0_2e_i_2e_i - llvm_cbe__2e_sroa_2e_384_2e_1_2e_i_2e_i)) / (llvm_cbe__unwrap200_2e_i_2e_i * llvm_cbe__unwrap200_2e_i_2e_i);
  llvm_cbe__27_de152_2e_1_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe__27_de182_2e_0_2e_i_2e_i;   /* for PHI node */
  llvm_cbe__27_de171_2e_0_2e_i_2e_i__PHI_TEMPORARY = _475;   /* for PHI node */
  goto llvm_cbe_invert29_2e_i_2e_i;

  do {     /* Syntactic loop 'invert33.i.i' to make GCC happy */
llvm_cbe_invert33_2e_i_2e_i:
  llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i = llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i__PHI_TEMPORARY;
  if ((llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i == llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_invert33_amerge_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert33_active_2e_i_2e_i;
  }

llvm_cbe_invert33_active_2e_i_2e_i:
  llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)[((int64_t)(llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i << 3))]));
  _476 = *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i;
  *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i = (_476 + _245);
  goto llvm_cbe_invert33_amerge_2e_i_2e_i;

llvm_cbe_invert33_amerge_2e_i_2e_i:
  _477 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i, -1);
  if ((llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i == llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_invert33_amerge_2e_i_2e_i_2e_1;
  } else {
    goto llvm_cbe_invert33_active_2e_i_2e_i_2e_1;
  }

llvm_cbe_invert33_active_2e_i_2e_i_2e_1:
  llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_1 = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)[((int64_t)(_477 << 3))]));
  _478 = *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_1;
  *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_1 = (_478 + _245);
  goto llvm_cbe_invert33_amerge_2e_i_2e_i_2e_1;

llvm_cbe_invert33_amerge_2e_i_2e_i_2e_1:
  _479 = llvm_add_u64(llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i, -2);
  if ((_477 == UINT64_C(0))) {
    llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY = _245;   /* for PHI node */
    goto llvm_cbe_invert31_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i__PHI_TEMPORARY = _479;   /* for PHI node */
    goto llvm_cbe_invert33_2e_i_2e_i;
  }

  } while (1); /* end of syntactic loop 'invert33.i.i' */
llvm_cbe_invert34_2e_i_2e_i:
  if (llvm_cbe__2e_sroa_2e_364_2e_1_2e_i_2e_i) {
    goto llvm_cbe_invert19_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert18_2e_i_2e_i;
  }

llvm_cbe_invert35_2e_i_2e_i:
  switch (llvm_cbe__cache216_2e_0_2e_i_2e_i) {
  default:
    llvm_cbe__27_de152_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de171_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert29_2e_i_2e_i;
  case ((uint8_t)0):
    goto llvm_cbe_invert24_2e_i_2e_i;
  case ((uint8_t)1):
    llvm_cbe__27_de147_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert26_2e_i_2e_i;
  case ((uint8_t)2):
    llvm_cbe__27_de152_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert28_2e_i_2e_i;
  }

llvm_cbe_invert36_2e_i_2e_i:
  switch (llvm_cbe__cache218_2e_0_2e_i_2e_i) {
  default:
    llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert31_2e_i_2e_i;
  case ((uint8_t)0):
    goto llvm_cbe_invert35_2e_i_2e_i;
  case ((uint8_t)1):
    goto llvm_cbe_invert24_2e_i_2e_i;
  case ((uint8_t)2):
    llvm_cbe__27_de147_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert26_2e_i_2e_i;
  case ((uint8_t)3):
    llvm_cbe__27_de152_2e_1_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__27_de171_2e_0_2e_i_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_invert29_2e_i_2e_i;
  }

llvm_cbe_invert_2e_loopexit_2e_i_2e_i:
  llvm_cbe__unwrap222_2e_i_2e_i = (llvm_add_u64(llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i, INT64_C(2305843009213693951))) & INT64_C(2305843009213693951);
  if (((llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i & 1) == UINT64_C(0))) {
    llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr__PHI_TEMPORARY = llvm_cbe__unwrap222_2e_i_2e_i;   /* for PHI node */
    goto llvm_cbe_invert33_2e_i_2e_i_2e_prol_2e_loopexit;
  } else {
    goto llvm_cbe_invert33_2e_i_2e_i_2e_prol;
  }

llvm_cbe_invert33_2e_i_2e_i_2e_prol:
  if ((llvm_cbe__cache208_2e_sroa_2e_0_2e_0_2e_i_2e_i == llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)) {
    goto llvm_cbe_invert33_amerge_2e_i_2e_i_2e_prol;
  } else {
    goto llvm_cbe_invert33_active_2e_i_2e_i_2e_prol;
  }

llvm_cbe_invert33_active_2e_i_2e_i_2e_prol:
  llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_prol = ((&((uint8_t*)llvm_cbe__2e_sroa_2e_356_2e_1_2e_i_2e_i)[((int64_t)(llvm_cbe__unwrap222_2e_i_2e_i << 3))]));
  _480 = *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_prol;
  *(double*)llvm_cbe_scevgep_27_ipg_unwrap_2e_i_2e_i_2e_prol = (_480 + _245);
  goto llvm_cbe_invert33_amerge_2e_i_2e_i_2e_prol;

llvm_cbe_invert33_amerge_2e_i_2e_i_2e_prol:
  _481 = llvm_add_u64(llvm_cbe__unwrap222_2e_i_2e_i, -1);
  llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr__PHI_TEMPORARY = _481;   /* for PHI node */
  goto llvm_cbe_invert33_2e_i_2e_i_2e_prol_2e_loopexit;

llvm_cbe_invert33_2e_i_2e_i_2e_prol_2e_loopexit:
  llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr = llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr__PHI_TEMPORARY;
  if (((llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i & INT64_C(2305843009213693951)) == UINT64_C(1))) {
    llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY = _245;   /* for PHI node */
    goto llvm_cbe_invert31_2e_i_2e_i;
  } else {
    llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i__PHI_TEMPORARY = llvm_cbe_iv_27_ac_2e_0_2e_i_2e_i_2e_unr;   /* for PHI node */
    goto llvm_cbe_invert33_2e_i_2e_i;
  }

llvm_cbe_invert37_2e_i_2e_i:
  if ((llvm_cbe__cache208_2e_sroa_2e_4_2e_0_2e_i_2e_i == UINT64_C(0))) {
    llvm_cbe__27_de182_2e_0_2e_i_2e_i__PHI_TEMPORARY = _245;   /* for PHI node */
    goto llvm_cbe_invert31_2e_i_2e_i;
  } else {
    goto llvm_cbe_invert_2e_loopexit_2e_i_2e_i;
  }

llvm_cbe_invert38_2e_i_2e_i:
  switch (llvm_cbe__cache230_2e_0_2e_i_2e_i) {
  default:
    goto llvm_cbe_differk_epinow2_density_raw_2e_exit;
  case ((uint8_t)9):
    goto llvm_cbe_invert37_2e_i_2e_i;
  case ((uint8_t)8):
    goto llvm_cbe_invert22_2e_i_2e_i;
  case ((uint8_t)2):
    goto llvm_cbe_invert34_2e_i_2e_i;
  case ((uint8_t)3):
    goto llvm_cbe_invert36_2e_i_2e_i;
  case ((uint8_t)7):
    goto llvm_cbe_invert20_2e_i_2e_i;
  case ((uint8_t)5):
    goto llvm_cbe_invert14_2e_i_2e_i;
  case ((uint8_t)6):
    goto llvm_cbe_invert16_2e_i_2e_i;
  }

llvm_cbe_differk_epinow2_density_raw_2e_exit:
   /*tail*/ free(llvm_cbe_calloc40_2e_i_2e_i);
   /*tail*/ free(llvm_cbe_calloc41_2e_i_2e_i);
   /*tail*/ free(llvm_cbe_calloc39_2e_i_2e_i);
   /*tail*/ free(_207);
   /*tail*/ free(llvm_cbe__27_mi32_2e_i_2e_i);
   /*tail*/ free(_206);
   /*tail*/ free(llvm_cbe_calloc38_2e_i_2e_i);
   /*tail*/ free(_205);
   /*tail*/ free(_204);
   /*tail*/ free(llvm_cbe_calloc37_2e_i_2e_i);
   /*tail*/ free(_203);
   /*tail*/ free(llvm_cbe__27_mi35_2e_i_2e_i);
   /*tail*/ free(_202);
   /*tail*/ free(llvm_cbe_calloc36_2e_i_2e_i);
   /*tail*/ free(_201);
   /*tail*/ free(_200);
   /*tail*/ free(llvm_cbe__27_mi37_2e_i_2e_i);
   /*tail*/ free(_199);
   /*tail*/ free(_198);
   /*tail*/ free(_196);
   /*tail*/ free(llvm_cbe_calloc35_2e_i_2e_i);
   /*tail*/ free(_195);
   /*tail*/ free(llvm_cbe__27_mi43_2e_i_2e_i);
   /*tail*/ free(_191);
   /*tail*/ free(llvm_cbe_calloc34_2e_i_2e_i);
   /*tail*/ free(_190);
   /*tail*/ free(llvm_cbe_calloc33_2e_i_2e_i);
   /*tail*/ free(_186);
   /*tail*/ free(llvm_cbe__27_mi49_2e_i_2e_i);
   /*tail*/ free(_185);
   /*tail*/ free(_183);
   /*tail*/ free(llvm_cbe_calloc_2e_i_2e_i);
   /*tail*/ free(_182);
}


static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv(void* _567) {
  void* _568;
  uint32_t _569;
  void* _570;
  uint64_t _571;
  void* _572;
  double _573;
  double _574;
  double _575;
  double _575__PHI_TEMPORARY;

  _568 = *(void**)_567;
  _569 = *(uint32_t*)_568;
  if ((_569 == 0u)) {
    goto _576;
  } else {
    _575__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _577;
  }

_576:
  _570 = *(void**)(((&((uint8_t*)_567)[((int64_t)8)])));
  _571 = *(uint64_t*)(((&((uint8_t*)_570)[((int64_t)8)])));
  if ((((int64_t)_571) < ((int64_t)UINT64_C(1)))) {
    goto _578;
  } else {
    goto _579;
  }

_578:
  *(uint32_t*)_568 = 3;
  _575__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _577;

_579:
  _572 = *(void**)_570;
  _573 = *(double*)_572;
  _574 =  /*tail*/ exp(_573);
  _575__PHI_TEMPORARY = _574;   /* for PHI node */
  goto _577;

_577:
  _575 = _575__PHI_TEMPORARY;
  return _575;
}


static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv(void* _580) {
  void* _581;
  uint32_t _582;
  void* _583;
  void* _584;
  uint64_t _585;
  void* llvm_cbe__2e_pre;
  void* llvm_cbe_invariant_2e_gep;
  double _586;
  double _586__PHI_TEMPORARY;
  uint64_t _587;
  uint64_t _587__PHI_TEMPORARY;
  double _588;
  double _589;
  double _590;
  double _590__PHI_TEMPORARY;
  void* _591;
  void* llvm_cbe_calloc;
  void* _592;
  void* _593;
  uint64_t _594;
  uint64_t _594__PHI_TEMPORARY;
  uint64_t _595;
  void* _596;
  double _597;
  uint64_t _598;
  uint32_t llvm_cbe__2e_sink;
  uint32_t llvm_cbe__2e_sink__PHI_TEMPORARY;
  void* _599;
  void* _599__PHI_TEMPORARY;
  uint64_t _600;
  uint64_t _600__PHI_TEMPORARY;
  struct l_unnamed_1 _601;
  struct l_unnamed_1 _602;

  _581 = *(void**)_580;
  _582 = *(uint32_t*)_581;
  if ((_582 == 0u)) {
    goto _603;
  } else {
    _599__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _600__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6;
  }

_603:
  _583 = *(void**)(((&((uint8_t*)_580)[((int64_t)8)])));
  _584 = ((&((uint8_t*)_583)[((int64_t)8)]));
  _585 = *(uint64_t*)_584;
  if ((((int64_t)_585) > ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_preheader7_2e_preheader;
  } else {
    _590__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  }

llvm_cbe__2e_preheader7_2e_preheader:
  if ((((uint64_t)(llvm_add_u64(_585, -1))) > ((uint64_t)(llvm_add_u64(_585, -2))))) {
    goto llvm_cbe__2e_preheader7_2e_preheader_2e_split;
  } else {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6_2e_sink_2e_split;
  }

llvm_cbe__2e_preheader7_2e_preheader_2e_split:
  llvm_cbe__2e_pre = *(void**)_583;
  llvm_cbe_invariant_2e_gep = ((&((uint8_t*)llvm_cbe__2e_pre)[((int64_t)-8)]));
  _586__PHI_TEMPORARY = 0;   /* for PHI node */
  _587__PHI_TEMPORARY = 2;   /* for PHI node */
  goto llvm_cbe__2e_preheader7;

  do {     /* Syntactic loop '.preheader7' to make GCC happy */
llvm_cbe__2e_preheader7:
  _586 = _586__PHI_TEMPORARY;
  _587 = _587__PHI_TEMPORARY;
  _588 = *(double*)(((&((double*)llvm_cbe_invariant_2e_gep)[((int64_t)_587)])));
  _589 = _586 + _588;
  if ((_587 != _585)) {
    _586__PHI_TEMPORARY = _589;   /* for PHI node */
    _587__PHI_TEMPORARY = (llvm_add_u64(_587, (((uint64_t)(llvm_cbe_bool)(_587 != _585)))));   /* for PHI node */
    goto llvm_cbe__2e_preheader7;
  } else {
    _590__PHI_TEMPORARY = _589;   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  }

  } while (1); /* end of syntactic loop '.preheader7' */
llvm_cbe__2e_loopexit9:
  _590 = _590__PHI_TEMPORARY;
  if ((((uint64_t)_585) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6_2e_sink_2e_split;
  } else {
    goto _604;
  }

_604:
  if ((_585 == UINT64_C(0))) {
    _599__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _600__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6;
  } else {
    goto _605;
  }

_605:
  _591 =  /*tail*/ malloc(16);
  if ((_591 == ((void*)/*NULL*/0))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 5;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6_2e_sink_2e_split;
  } else {
    goto _606;
  }

_606:
  llvm_cbe_calloc =  /*tail*/ calloc(1, (_585 << 3));
  if ((llvm_cbe_calloc == ((void*)/*NULL*/0))) {
    goto _607;
  } else {
    goto llvm_cbe__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit;
  }

_607:
   /*tail*/ free(_591);
  llvm_cbe__2e_sink__PHI_TEMPORARY = 5;   /* for PHI node */
  goto llvm_cbe__2e_loopexit6_2e_sink_2e_split;

llvm_cbe__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit:
  *(void**)_591 = llvm_cbe_calloc;
  _592 = ((&((uint8_t*)_581)[((int64_t)8)]));
  _593 = *(void**)_592;
  *(void**)(((&((uint8_t*)_591)[((int64_t)8)]))) = _593;
  *(void**)_592 = _591;
  if ((_585 == UINT64_C(1))) {
    _599__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    _600__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6;
  } else {
    _594__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  _594 = _594__PHI_TEMPORARY;
  _595 = *(uint64_t*)_584;
  if ((((int64_t)_594) > ((int64_t)_595))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6_2e_sink_2e_split;
  } else {
    goto _608;
  }

_608:
  _596 = *(void**)_583;
  _597 = *(double*)(((&((uint8_t*)(((&((double*)_596)[((int64_t)_594)]))))[((int64_t)-8)])));
  *(double*)(((&((double*)llvm_cbe_calloc)[((int64_t)(llvm_sub_u64(_585, _594)))]))) = (_597 / _590);
  _598 = llvm_add_u64(_594, (((uint64_t)(llvm_cbe_bool)(_594 != _585))));
  if ((_594 != _585)) {
    _594__PHI_TEMPORARY = _598;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  } else {
    _599__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    _600__PHI_TEMPORARY = _585;   /* for PHI node */
    goto llvm_cbe__2e_loopexit6;
  }

  } while (1); /* end of syntactic loop '.preheader' */
llvm_cbe__2e_loopexit6_2e_sink_2e_split:
  llvm_cbe__2e_sink = llvm_cbe__2e_sink__PHI_TEMPORARY;
  *(uint32_t*)_581 = llvm_cbe__2e_sink;
  _599__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _600__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit6;

llvm_cbe__2e_loopexit6:
  _599 = _599__PHI_TEMPORARY;
  _600 = _600__PHI_TEMPORARY;
  _601 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _601.field0 = _599;
  _602 = _601;
  _602.field1 = _600;
  return _602;
}


static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv(void* _609) {
  void* _610;
  uint32_t _611;
  void* _612;
  void* _613;
  double _614;
  void* _615;
  double _616;
  void* _617;
  uint64_t _618;
  uint64_t _619;
  uint64_t _620;
  uint64_t llvm_cbe_smin;
  void* llvm_cbe__2e_pre;
  void* llvm_cbe_invariant_2e_gep;
  double _621;
  double _621__PHI_TEMPORARY;
  uint64_t _622;
  uint64_t _622__PHI_TEMPORARY;
  double _623;
  double _624;
  double _625;
  double _625__PHI_TEMPORARY;
  double _626;
  double _627;
  double _628;
  struct l_vector_2_double _629;
  struct l_vector_2_double _630;
  struct l_vector_2_double _631;
  struct l_vector_2_double _631__PHI_TEMPORARY;
  struct l_vector_2_double _632;
  double _633;
  double _634;
  uint64_t _635;
  double _636;
  double _637;
  double _637__PHI_TEMPORARY;
  uint64_t _638;
  uint64_t _638__PHI_TEMPORARY;
  double _639;
  uint64_t _640;
  uint64_t _640__PHI_TEMPORARY;
  struct l_vector_2_double _641;
  struct l_vector_2_double _641__PHI_TEMPORARY;
  uint64_t _642;
  void* _643;
  double _644;
  double _645;
  double _646;
  uint32_t _647;
  double _648;
  struct l_vector_2_double _649;
  struct l_vector_2_double _650;
  struct l_vector_2_double _651;
  uint64_t _652;
  double _653;
  double _653__PHI_TEMPORARY;

  _610 = *(void**)_609;
  _611 = *(uint32_t*)_610;
  if ((_611 == 0u)) {
    goto _654;
  } else {
    _653__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit8;
  }

_654:
  _612 = *(void**)(((&((uint8_t*)_609)[((int64_t)8)])));
  _613 = *(void**)(((&((uint8_t*)_609)[((int64_t)16)])));
  _614 = *(double*)_613;
  _615 = *(void**)(((&((uint8_t*)_609)[((int64_t)24)])));
  _616 = *(double*)_615;
  _617 = *(void**)(((&((uint8_t*)_609)[((int64_t)32)])));
  _618 = *(uint64_t*)_617;
  _619 = *(uint64_t*)(((&((uint8_t*)_612)[((int64_t)8)])));
  _620 = llvm_add_u64(_619, -1);
  if ((((int64_t)_620) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto llvm_cbe__2e_preheader12_2e_preheader;
  } else {
    _625__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit14;
  }

llvm_cbe__2e_preheader12_2e_preheader:
  llvm_cbe_smin =  /*tail*/ llvm_OC_smin_OC_i64(_619, 0);
  if ((((uint64_t)(llvm_sub_u64(_619, llvm_cbe_smin))) > ((uint64_t)_620))) {
    goto llvm_cbe__2e_preheader12_2e_preheader_2e_split;
  } else {
    goto llvm_cbe__2e_loopexit;
  }

llvm_cbe__2e_preheader12_2e_preheader_2e_split:
  llvm_cbe__2e_pre = *(void**)_612;
  llvm_cbe_invariant_2e_gep = ((&((uint8_t*)llvm_cbe__2e_pre)[((int64_t)-8)]));
  _621__PHI_TEMPORARY = 0;   /* for PHI node */
  _622__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_preheader12;

  do {     /* Syntactic loop '.preheader12' to make GCC happy */
llvm_cbe__2e_preheader12:
  _621 = _621__PHI_TEMPORARY;
  _622 = _622__PHI_TEMPORARY;
  _623 = *(double*)(((&((double*)llvm_cbe_invariant_2e_gep)[((int64_t)(llvm_sub_u64(_619, _622)))])));
  _624 = _621 + (_623 * (((double)(uint64_t)_622)));
  if ((_622 != _620)) {
    _621__PHI_TEMPORARY = _624;   /* for PHI node */
    _622__PHI_TEMPORARY = (llvm_add_u64(_622, (((uint64_t)(llvm_cbe_bool)(_622 != _620)))));   /* for PHI node */
    goto llvm_cbe__2e_preheader12;
  } else {
    _625__PHI_TEMPORARY = _624;   /* for PHI node */
    goto llvm_cbe__2e_loopexit14;
  }

  } while (1); /* end of syntactic loop '.preheader12' */
llvm_cbe__2e_loopexit14:
  _625 = _625__PHI_TEMPORARY;
  _626 = (_614 + -1) / (_614 * _625);
  _627 = llvm_select_f64((llvm_fcmp_uno(_626, 0)), _626, (llvm_select_f64((llvm_fcmp_olt(_626, -1)), -1, _626)));
  _628 =  /*tail*/ llvm_OC_fabs_OC_f64((_616 + 1));
  if ((llvm_select_llvm_cbe_bool((((int64_t)_618) > ((int64_t)UINT64_C(0))), (llvm_fcmp_ogt(_628, _616)), 0))) {
    goto _655;
  } else {
    _653__PHI_TEMPORARY = _627;   /* for PHI node */
    goto llvm_cbe__2e_loopexit8;
  }

_655:
  _629 = /*undef*/llvm_ctor_f64x2(0, 0);
  _629.vector[UINT64_C(0)] = _614;
  _630 = _629;
  _630.vector[UINT64_C(1)] = (-(_614));
  _637__PHI_TEMPORARY = _627;   /* for PHI node */
  _638__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _656;

  do {     /* Syntactic loop '' to make GCC happy */
_656:
  _637 = _637__PHI_TEMPORARY;
  _638 = _638__PHI_TEMPORARY;
  if ((((int64_t)_620) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto _657;
  } else {
    _631__PHI_TEMPORARY = llvm_ctor_f64x2(0, 0);   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  }

_657:
  _639 = -(_637);
  _640__PHI_TEMPORARY = 0;   /* for PHI node */
  _641__PHI_TEMPORARY = llvm_ctor_f64x2(0, 0);   /* for PHI node */
  goto _658;

  do {     /* Syntactic loop '' to make GCC happy */
_658:
  _640 = _640__PHI_TEMPORARY;
  _641 = _641__PHI_TEMPORARY;
  _642 = llvm_sub_u64(_619, _640);
  if ((((int64_t)_642) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _659;
  }

_659:
  _643 = *(void**)_612;
  _644 = *(double*)(((&((uint8_t*)(((&((double*)_643)[((int64_t)_642)]))))[((int64_t)-8)])));
  _645 = ((double)(uint64_t)_640);
  _646 =  /*tail*/ exp((_639 * _645));
  _647 = *(uint32_t*)_610;
  if ((_647 == 0u)) {
    goto _660;
  } else {
    _653__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit8;
  }

_660:
  _648 = _644 * _646;
  _649 = /*undef*/llvm_ctor_f64x2(0, 0);
  _649.vector[UINT64_C(0)] = _648;
  _650 = _649;
  _650.vector[UINT64_C(1)] = (_648 * _645);
  _651 = llvm_fadd_f64x2(_641, _650);
  _652 = llvm_add_u64(_640, (((uint64_t)(llvm_cbe_bool)(_640 != _620))));
  if ((_640 != _620)) {
    _640__PHI_TEMPORARY = _652;   /* for PHI node */
    _641__PHI_TEMPORARY = _651;   /* for PHI node */
    goto _658;
  } else {
    _631__PHI_TEMPORARY = _651;   /* for PHI node */
    goto llvm_cbe__2e_loopexit9;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit9:
  _631 = _631__PHI_TEMPORARY;
  _632 = llvm_fmul_f64x2(_630, _631);
  _633 = (((_632).vector[UINT64_C(0)]) + -1) / ((_632).vector[UINT64_C(1)]);
  _634 = _637 - _633;
  _635 = llvm_add_u64(_638, 1);
  _636 =  /*tail*/ llvm_OC_fabs_OC_f64(_633);
  if ((llvm_select_llvm_cbe_bool((((int64_t)_635) < ((int64_t)_618)), (llvm_fcmp_ogt(_636, _616)), 0))) {
    _637__PHI_TEMPORARY = _634;   /* for PHI node */
    _638__PHI_TEMPORARY = _635;   /* for PHI node */
    goto _656;
  } else {
    _653__PHI_TEMPORARY = _634;   /* for PHI node */
    goto llvm_cbe__2e_loopexit8;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit:
  *(uint32_t*)_610 = 3;
  _653__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit8;

llvm_cbe__2e_loopexit8:
  _653 = _653__PHI_TEMPORARY;
  return _653;
}


static double _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv(void* _661) {
  void* _662;
  uint32_t _663;
  void* _664;
  void* _665;
  uint64_t _666;
  uint64_t _667;
  uint64_t _668;
  void* llvm_cbe__2e_pre;
  void* llvm_cbe_invariant_2e_gep;
  uint64_t _669;
  uint64_t _669__PHI_TEMPORARY;
  double _670;
  double _670__PHI_TEMPORARY;
  uint64_t _671;
  double _672;
  double _673;
  double _673__PHI_TEMPORARY;
  double _674;
  double _675;
  uint32_t _676;
  llvmBitCastUnion _677__BITCAST_TEMPORARY;
  double _678;
  double _679;
  double _680;
  double _680__PHI_TEMPORARY;

  _662 = *(void**)_661;
  _663 = *(uint32_t*)_662;
  if ((_663 == 0u)) {
    goto _681;
  } else {
    _680__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  }

_681:
  _664 = *(void**)(((&((uint8_t*)_661)[((int64_t)8)])));
  _665 = *(void**)(((&((uint8_t*)_661)[((int64_t)16)])));
  _666 = *(uint64_t*)_665;
  _667 = *(uint64_t*)(((&((uint8_t*)_664)[((int64_t)8)])));
  _668 =  /*tail*/ llvm_OC_smin_OC_i64(_666, _667);
  if ((((int64_t)_668) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit;
  } else {
    goto llvm_cbe__2e_preheader_2e_preheader;
  }

llvm_cbe__2e_preheader_2e_preheader:
  if ((((uint64_t)_667) > ((uint64_t)(llvm_add_u64(_668, -1))))) {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_split;
  } else {
    goto _682;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_split:
  llvm_cbe__2e_pre = *(void**)_664;
  llvm_cbe_invariant_2e_gep = ((&((uint8_t*)llvm_cbe__2e_pre)[((int64_t)-8)]));
  _669__PHI_TEMPORARY = 1;   /* for PHI node */
  _670__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_preheader;

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  _669 = _669__PHI_TEMPORARY;
  _670 = _670__PHI_TEMPORARY;
  _671 = *(uint64_t*)(((&((uint64_t*)llvm_cbe_invariant_2e_gep)[((int64_t)_669)])));
  _672 = _670 + (((double)(int64_t)_671));
  if ((_669 != _668)) {
    _669__PHI_TEMPORARY = (llvm_add_u64(_669, (((uint64_t)(llvm_cbe_bool)(_669 != _668)))));   /* for PHI node */
    _670__PHI_TEMPORARY = _672;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  } else {
    _673__PHI_TEMPORARY = _672;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_thread;
  }

  } while (1); /* end of syntactic loop '.preheader' */
_682:
  *(uint32_t*)_662 = 3;
  _680__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

llvm_cbe__2e_loopexit:
  if ((_668 == UINT64_C(0))) {
    _680__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  } else {
    _673__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_thread;
  }

llvm_cbe__2e_loopexit_2e_thread:
  _673 = _673__PHI_TEMPORARY;
  _674 = _673 / (((double)(int64_t)_668));
  if ((llvm_fcmp_olt(_674, 0))) {
    goto _683;
  } else {
    goto _684;
  }

_683:
  *(uint32_t*)_662 = 4;
  _680__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

_684:
  _675 =  /*tail*/ log(_674);
  _676 = *(uint32_t*)_662;
  if ((_676 == 0u)) {
    goto _685;
  } else {
    _680__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  }

_685:
  if ((llvm_fcmp_uno(_675, 0))) {
    _680__PHI_TEMPORARY = _675;   /* for PHI node */
    goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  } else {
    goto _686;
  }

_686:
  _678 = llvm_select_f64(((llvm_fcmp_une(_675, 0)) | (((int64_t)((_677__BITCAST_TEMPORARY.Double = _675, _677__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))), 0, _675);
  _679 = llvm_select_f64((llvm_fcmp_ogt(_675, _678)), _675, _678);
  _680__PHI_TEMPORARY = _679;   /* for PHI node */
  goto llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

llvm_cbe__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit:
  _680 = _680__PHI_TEMPORARY;
  return _680;
}


static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv(void* _687) {
  void* _688;
  uint32_t _689;
  void* _690;
  uint64_t _691;
  void* _692;
  uint64_t _693;
  void* _694;
  double _695;
  void* _696;
  double _697;
  double _698;
  uint32_t _699;
  void* _700;
  void* _701;
  void* _702;
  void* _703;
  struct l_unnamed_1 _704;
  struct l_unnamed_1 _705;
  struct l_unnamed_1 _706;
  struct l_unnamed_1 _706__PHI_TEMPORARY;
  void* _707;
  uint64_t _708;
  void* _709;
  void* _709__PHI_TEMPORARY;
  uint64_t _710;
  uint64_t _710__PHI_TEMPORARY;
  struct l_unnamed_1 _711;
  struct l_unnamed_1 _712;

  _688 = *(void**)_687;
  _689 = *(uint32_t*)_688;
  if ((_689 == 0u)) {
    goto _713;
  } else {
    _709__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _710__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _714;
  }

_713:
  _690 = *(void**)(((&((uint8_t*)_687)[((int64_t)8)])));
  _691 = *(uint64_t*)(((&((uint8_t*)_690)[((int64_t)8)])));
  if ((((int64_t)_691) < ((int64_t)UINT64_C(2)))) {
    goto _715;
  } else {
    goto _716;
  }

_715:
  *(uint32_t*)_688 = 3;
  _709__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _710__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _714;

_716:
  _692 = *(void**)(((&((uint8_t*)_687)[((int64_t)24)])));
  _693 = *(uint64_t*)_692;
  _694 = *(void**)(((&((uint8_t*)_687)[((int64_t)16)])));
  _695 = *(double*)_694;
  _696 = *(void**)_690;
  _697 = *(double*)(((&((uint8_t*)_696)[((int64_t)8)])));
  _698 =  /*tail*/ exp((_697 - (_695 * (((double)(int64_t)_693)))));
  _699 = *(uint32_t*)_688;
  if ((_699 == 0u)) {
    goto _717;
  } else {
    _709__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _710__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _714;
  }

_717:
  _700 =  /*tail*/ malloc(16);
  if ((_700 == ((void*)/*NULL*/0))) {
    goto _718;
  } else {
    goto _719;
  }

_719:
  _701 =  /*tail*/ malloc(8);
  if ((_701 == ((void*)/*NULL*/0))) {
    goto _720;
  } else {
    goto _721;
  }

_720:
   /*tail*/ free(_700);
  goto _718;

_718:
  *(uint32_t*)_688 = 5;
  _706__PHI_TEMPORARY = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);   /* for PHI node */
  goto _722;

_721:
  *(void**)_700 = _701;
  _702 = ((&((uint8_t*)_688)[((int64_t)8)]));
  _703 = *(void**)_702;
  *(void**)(((&((uint8_t*)_700)[((int64_t)8)]))) = _703;
  *(void**)_702 = _700;
  _704 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _704.field0 = _701;
  _705 = _704;
  _705.field1 = 1;
  *(double*)_701 = _698;
  _706__PHI_TEMPORARY = _705;   /* for PHI node */
  goto _722;

_722:
  _706 = _706__PHI_TEMPORARY;
  _707 = (_706.field0);
  _708 = (_706.field1);
  _709__PHI_TEMPORARY = _707;   /* for PHI node */
  _710__PHI_TEMPORARY = _708;   /* for PHI node */
  goto _714;

_714:
  _709 = _709__PHI_TEMPORARY;
  _710 = _710__PHI_TEMPORARY;
  _711 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _711.field0 = _709;
  _712 = _711;
  _712.field1 = _710;
  return _712;
}


static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv(void* _723) {
  void* _724;
  uint32_t _725;
  void* _726;
  uint64_t _727;
  uint64_t _728;
  uint64_t _729;
  uint64_t _730;
  uint64_t _731;
  uint64_t _731__PHI_TEMPORARY;
  void* _732;
  uint64_t _733;
  uint64_t _734;
  void* _735;
  void* _736;
  void* _737;
  void* _738;
  void* _739;
  void* _739__PHI_TEMPORARY;
  void* _740;
  void* _741;
  void* _742;
  uint64_t _743;
  uint64_t llvm_cbe_umin;
  uint64_t llvm_cbe_n_2e_vec;
  uint64_t _744;
  uint64_t llvm_cbe_index;
  uint64_t llvm_cbe_index__PHI_TEMPORARY;
  struct l_vector_2_double llvm_cbe_wide_2e_load;
  uint64_t llvm_cbe_index_2e_next;
  uint64_t llvm_cbe__2e_ph34;
  uint64_t llvm_cbe__2e_ph34__PHI_TEMPORARY;
  double _745;
  uint64_t _746;
  uint64_t _747;
  uint64_t _747__PHI_TEMPORARY;
  void* _748;
  void* _749;
  void* _750;
  void* _751;
  void* _752;
  uint64_t _753;
  uint64_t _754;
  uint64_t _755;
  uint64_t _756;
  uint64_t _757;
  llvm_cbe_bool _758;
  uint64_t _759;
  uint64_t _760;
  uint64_t _760__PHI_TEMPORARY;
  uint64_t _761;
  uint64_t _762;
  uint64_t _763;
  double _764;
  uint64_t _765;
  uint64_t _766;
  double _767;
  double _767__PHI_TEMPORARY;
  uint64_t _768;
  uint64_t _768__PHI_TEMPORARY;
  uint64_t _769;
  uint64_t _770;
  double _771;
  void* _772;
  double _773;
  double _774;
  uint64_t _775;
  double _776;
  double _777;
  double _778;
  uint32_t _779;
  double _780;
  double _781;
  double _781__PHI_TEMPORARY;
  double _782;
  double _783;
  double _783__PHI_TEMPORARY;
  uint64_t _784;
  uint32_t _785;
  uint32_t _786;
  uint32_t _787;
  uint32_t _787__PHI_TEMPORARY;
  void* _788;
  void* _788__PHI_TEMPORARY;
  uint64_t _789;
  uint64_t _789__PHI_TEMPORARY;
  struct l_unnamed_1 _790;
  struct l_unnamed_1 _791;

  _724 = *(void**)_723;
  _725 = *(uint32_t*)_724;
  if ((_725 == 0u)) {
    goto _792;
  } else {
    _788__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _789__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit17;
  }

_792:
  _726 = *(void**)(((&((uint8_t*)_723)[((int64_t)8)])));
  _727 = *(uint64_t*)(((&((uint8_t*)_726)[((int64_t)8)])));
  _728 = *(uint64_t*)_726;
  if ((((int64_t)_727) < ((int64_t)_728))) {
    _731__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _793;
  } else {
    goto _794;
  }

_794:
  _729 = llvm_sub_u64(_727, _728);
  if ((((uint64_t)_729) > ((uint64_t)UINT64_C(9223372036854775806)))) {
    _787__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _795;
  }

_795:
  _730 = llvm_add_u64(_729, 1);
  _731__PHI_TEMPORARY = _730;   /* for PHI node */
  goto _793;

_793:
  _731 = _731__PHI_TEMPORARY;
  _732 = *(void**)(((&((uint8_t*)_723)[((int64_t)24)])));
  _733 = *(uint64_t*)(((&((uint8_t*)_732)[((int64_t)8)])));
  _734 = llvm_add_u64(_733, _731);
  if ((((uint64_t)_734) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    _787__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _796;
  }

_796:
  if ((_734 == UINT64_C(0))) {
    _739__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    goto _797;
  } else {
    goto _798;
  }

_798:
  _735 =  /*tail*/ malloc(16);
  if ((_735 == ((void*)/*NULL*/0))) {
    _787__PHI_TEMPORARY = 5;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _799;
  }

_799:
  _736 =  /*tail*/ calloc(1, (_734 << 3));
  if ((_736 == ((void*)/*NULL*/0))) {
    goto _800;
  } else {
    goto _801;
  }

_800:
   /*tail*/ free(_735);
  _787__PHI_TEMPORARY = 5;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

_801:
  *(void**)_735 = _736;
  _737 = ((&((uint8_t*)_724)[((int64_t)8)]));
  _738 = *(void**)_737;
  *(void**)(((&((uint8_t*)_735)[((int64_t)8)]))) = _738;
  *(void**)_737 = _735;
  _739__PHI_TEMPORARY = _736;   /* for PHI node */
  goto _797;

_797:
  _739 = _739__PHI_TEMPORARY;
  _740 = ((&((uint8_t*)_739)[((int64_t)-8)]));
  if ((((int64_t)_733) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit21;
  } else {
    goto _802;
  }

_802:
  _741 = *(void**)_732;
  _742 = ((&((uint8_t*)_741)[((int64_t)-8)]));
  _743 = llvm_add_u64(_734, 1);
  llvm_cbe_umin =  /*tail*/ llvm_OC_umin_OC_i64(_734, (llvm_add_u64(_733, -1)));
  if ((llvm_select_llvm_cbe_bool((((uint64_t)llvm_cbe_umin) < ((uint64_t)UINT64_C(4))), 1, (((uint64_t)(llvm_sub_u64((((uint64_t)(uintptr_t)_739)), (((uint64_t)(uintptr_t)_741))))) < ((uint64_t)UINT64_C(32)))))) {
    llvm_cbe__2e_ph34__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph_2e_preheader;
  } else {
    goto llvm_cbe_vector_2e_ph;
  }

llvm_cbe_vector_2e_ph:
  llvm_cbe_n_2e_vec = llvm_cbe_umin & INT64_C(2305843009213693950);
  _744 = llvm_cbe_umin | 1;
  llvm_cbe_index__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_vector_2e_body;

  do {     /* Syntactic loop 'vector.body' to make GCC happy */
llvm_cbe_vector_2e_body:
  llvm_cbe_index = llvm_cbe_index__PHI_TEMPORARY;
  llvm_cbe_wide_2e_load = __UNALIGNED_LOAD__(struct l_vector_2_double, 8, (((&((double*)_741)[((int64_t)llvm_cbe_index)]))));
  __UNALIGNED_LOAD__(struct l_vector_2_double, 8, (((&((double*)_739)[((int64_t)llvm_cbe_index)])))) = llvm_cbe_wide_2e_load;
  llvm_cbe_index_2e_next = llvm_add_u64(llvm_cbe_index, 2);
  if ((llvm_cbe_index_2e_next == llvm_cbe_n_2e_vec)) {
    llvm_cbe__2e_ph34__PHI_TEMPORARY = _744;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph_2e_preheader;
  } else {
    llvm_cbe_index__PHI_TEMPORARY = llvm_cbe_index_2e_next;   /* for PHI node */
    goto llvm_cbe_vector_2e_body;
  }

  } while (1); /* end of syntactic loop 'vector.body' */
llvm_cbe_scalar_2e_ph_2e_preheader:
  llvm_cbe__2e_ph34 = llvm_cbe__2e_ph34__PHI_TEMPORARY;
  _747__PHI_TEMPORARY = llvm_cbe__2e_ph34;   /* for PHI node */
  goto llvm_cbe_scalar_2e_ph;

  do {     /* Syntactic loop 'scalar.ph' to make GCC happy */
llvm_cbe_scalar_2e_ph:
  _747 = _747__PHI_TEMPORARY;
  if ((_747 == _743)) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _803;
  }

_803:
  _745 = *(double*)(((&((double*)_742)[((int64_t)_747)])));
  *(double*)(((&((double*)_740)[((int64_t)_747)]))) = _745;
  _746 = llvm_add_u64(_747, 1);
  if ((_747 == _733)) {
    goto llvm_cbe__2e_loopexit21;
  } else {
    _747__PHI_TEMPORARY = _746;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph;
  }

  } while (1); /* end of syntactic loop 'scalar.ph' */
llvm_cbe__2e_loopexit21:
  if ((((int64_t)_731) < ((int64_t)UINT64_C(1)))) {
    _788__PHI_TEMPORARY = _739;   /* for PHI node */
    _789__PHI_TEMPORARY = _734;   /* for PHI node */
    goto llvm_cbe__2e_loopexit17;
  } else {
    goto _804;
  }

_804:
  _748 = *(void**)(((&((uint8_t*)_723)[((int64_t)32)])));
  _749 = *(void**)(((&((uint8_t*)_723)[((int64_t)40)])));
  _750 = *(void**)(((&((uint8_t*)_723)[((int64_t)48)])));
  _751 = *(void**)(((&((uint8_t*)_723)[((int64_t)56)])));
  _752 = ((&((uint8_t*)_751)[((int64_t)8)]));
  _753 = llvm_sub_u64(_727, _728);
  _754 = llvm_add_u64(_753, 1);
  _755 = llvm_add_u64(_728, -1);
  _756 = llvm_add_u64(_728, -2);
  _757 = llvm_select_u64((((int64_t)_727) < ((int64_t)_728)), 0, _754);
  _758 = (((int64_t)_727) < ((int64_t)_728)) | (((uint64_t)_753) > ((uint64_t)UINT64_C(9223372036854775806)));
  if (((((int64_t)_727) < ((int64_t)_728)) | (((uint64_t)_753) < ((uint64_t)UINT64_C(9223372036854775807))))) {
    _760__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_split;
  } else {
    _787__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

  do {     /* Syntactic loop '.split' to make GCC happy */
llvm_cbe__2e_split:
  _760 = _760__PHI_TEMPORARY;
  if ((((int64_t)_760) > ((int64_t)_757))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _805;
  }

_805:
  _761 = llvm_add_u64(_755, _760);
  _762 = *(uint64_t*)_748;
  if ((((int64_t)_761) > ((int64_t)_762))) {
    goto _806;
  } else {
    goto _807;
  }

_807:
  if (_758) {
    goto _808;
  } else {
    goto _809;
  }

_809:
  if ((((uint64_t)_760) > ((uint64_t)_754))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _810;
  }

_810:
  _763 = llvm_add_u64(_756, _760);
  if (((((int64_t)_763) < ((int64_t)UINT64_C(1))) | (((int64_t)_763) > ((int64_t)_734)))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _811;
  }

_811:
  _776 = *(double*)_749;
  _777 = *(double*)(((&((double*)_740)[((int64_t)_763)])));
  _778 =  /*tail*/ exp(_776);
  _779 = *(uint32_t*)_724;
  if ((_779 == 0u)) {
    goto _812;
  } else {
    _788__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _789__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit17;
  }

_812:
  _780 = _777 * _778;
  _783__PHI_TEMPORARY = _780;   /* for PHI node */
  goto _813;

_806:
  if (_758) {
    goto _814;
  } else {
    goto _815;
  }

_815:
  if ((((uint64_t)_760) > ((uint64_t)_754))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _816;
  }

_816:
  _764 = *(double*)_750;
  _765 = *(uint64_t*)_752;
  _766 =  /*tail*/ llvm_OC_smin_OC_i64((llvm_add_u64(_761, -1)), (llvm_add_u64(_765, -1)));
  if ((((int64_t)_766) > ((int64_t)UINT64_C(0)))) {
    _767__PHI_TEMPORARY = 0;   /* for PHI node */
    _768__PHI_TEMPORARY = 1;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  } else {
    _781__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit15;
  }

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  _767 = _767__PHI_TEMPORARY;
  _768 = _768__PHI_TEMPORARY;
  _769 = llvm_sub_u64(_761, _768);
  if (((((int64_t)_769) < ((int64_t)UINT64_C(1))) | (((int64_t)_769) > ((int64_t)_734)))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _817;
  }

_817:
  _770 = llvm_sub_u64(_765, _768);
  if (((((int64_t)_770) < ((int64_t)UINT64_C(1))) | (((int64_t)_770) > ((int64_t)_765)))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _818;
  }

_818:
  _771 = *(double*)(((&((double*)_740)[((int64_t)_769)])));
  _772 = *(void**)_751;
  _773 = *(double*)(((&((uint8_t*)(((&((double*)_772)[((int64_t)_770)]))))[((int64_t)-8)])));
  _774 = _767 + (_771 * _773);
  _775 = llvm_add_u64(_768, (((uint64_t)(llvm_cbe_bool)(_768 != _766))));
  if ((_768 != _766)) {
    _767__PHI_TEMPORARY = _774;   /* for PHI node */
    _768__PHI_TEMPORARY = _775;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  } else {
    _781__PHI_TEMPORARY = _774;   /* for PHI node */
    goto llvm_cbe__2e_loopexit15;
  }

  } while (1); /* end of syntactic loop '.preheader' */
llvm_cbe__2e_loopexit15:
  _781 = _781__PHI_TEMPORARY;
  _782 = _764 * _781;
  _783__PHI_TEMPORARY = _782;   /* for PHI node */
  goto _813;

_813:
  _783 = _783__PHI_TEMPORARY;
  _784 = llvm_add_u64(_760, _733);
  if (((((int64_t)_760) > ((int64_t)_731)) | (((int64_t)_784) < ((int64_t)UINT64_C(1))))) {
    _787__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _819;
  }

_819:
  *(double*)(((&((double*)_740)[((int64_t)_784)]))) = _783;
  _759 = llvm_add_u64(_760, 1);
  if ((_760 == _731)) {
    _788__PHI_TEMPORARY = _739;   /* for PHI node */
    _789__PHI_TEMPORARY = _734;   /* for PHI node */
    goto llvm_cbe__2e_loopexit17;
  } else {
    _760__PHI_TEMPORARY = _759;   /* for PHI node */
    goto llvm_cbe__2e_split;
  }

  } while (1); /* end of syntactic loop '.split' */
_808:
  _785 = llvm_select_u32((((int64_t)_727) < ((int64_t)_728)), 3, 8);
  _787__PHI_TEMPORARY = _785;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

_814:
  _786 = llvm_select_u32((((int64_t)_727) < ((int64_t)_728)), 3, 8);
  _787__PHI_TEMPORARY = _786;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

llvm_cbe__2e_loopexit:
  _787 = _787__PHI_TEMPORARY;
  *(uint32_t*)_724 = _787;
  _788__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _789__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit17;

llvm_cbe__2e_loopexit17:
  _788 = _788__PHI_TEMPORARY;
  _789 = _789__PHI_TEMPORARY;
  _790 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _790.field0 = _788;
  _791 = _790;
  _791.field1 = _789;
  return _791;
}


static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv(void* _820) {
  void* _821;
  uint32_t _822;
  void* _823;
  uint64_t _824;
  void* _825;
  void* _826;
  uint64_t _827;
  void* _828;
  void* _829;
  void* _830;
  void* _831;
  void* _832;
  uint64_t _833;
  uint64_t _834;
  uint64_t _834__PHI_TEMPORARY;
  uint64_t _835;
  void* _836;
  double _837;
  uint64_t _838;
  uint32_t _839;
  uint32_t _839__PHI_TEMPORARY;
  void* _840;
  void* _840__PHI_TEMPORARY;
  uint64_t _841;
  uint64_t _841__PHI_TEMPORARY;
  struct l_unnamed_1 _842;
  struct l_unnamed_1 _843;

  _821 = *(void**)_820;
  _822 = *(uint32_t*)_821;
  if ((_822 == 0u)) {
    goto _844;
  } else {
    _840__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _841__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit5;
  }

_844:
  _823 = *(void**)(((&((uint8_t*)_820)[((int64_t)8)])));
  _824 = *(uint64_t*)_823;
  _825 = *(void**)(((&((uint8_t*)_820)[((int64_t)16)])));
  _826 = *(void**)(((&((uint8_t*)_820)[((int64_t)24)])));
  _827 = *(uint64_t*)_826;
  if ((((uint64_t)_824) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    _839__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _845;
  }

_845:
  if ((_824 == UINT64_C(0))) {
    _840__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _841__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit5;
  } else {
    goto _846;
  }

_846:
  _828 =  /*tail*/ malloc(16);
  if ((_828 == ((void*)/*NULL*/0))) {
    _839__PHI_TEMPORARY = 5;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _847;
  }

_847:
  _829 =  /*tail*/ calloc(1, (_824 << 3));
  if ((_829 == ((void*)/*NULL*/0))) {
    goto _848;
  } else {
    goto _849;
  }

_848:
   /*tail*/ free(_828);
  _839__PHI_TEMPORARY = 5;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

_849:
  *(void**)_828 = _829;
  _830 = ((&((uint8_t*)_821)[((int64_t)8)]));
  _831 = *(void**)_830;
  *(void**)(((&((uint8_t*)_828)[((int64_t)8)]))) = _831;
  *(void**)_830 = _828;
  _832 = ((&((uint8_t*)_829)[((int64_t)-8)]));
  _833 = *(uint64_t*)(((&((uint8_t*)_825)[((int64_t)8)])));
  _834__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _850;

  do {     /* Syntactic loop '' to make GCC happy */
_850:
  _834 = _834__PHI_TEMPORARY;
  _835 = llvm_add_u64(_834, _827);
  if (((((int64_t)_834) > ((int64_t)_824)) | (llvm_select_llvm_cbe_bool((((int64_t)_835) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_835) > ((int64_t)_833)))))) {
    _839__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _851;
  }

_851:
  _836 = *(void**)_825;
  _837 = *(double*)(((&((uint8_t*)(((&((double*)_836)[((int64_t)_835)]))))[((int64_t)-8)])));
  *(double*)(((&((double*)_832)[((int64_t)_834)]))) = _837;
  _838 = llvm_add_u64(_834, (((uint64_t)(llvm_cbe_bool)(_834 != _824))));
  if ((_834 != _824)) {
    _834__PHI_TEMPORARY = _838;   /* for PHI node */
    goto _850;
  } else {
    _840__PHI_TEMPORARY = _829;   /* for PHI node */
    _841__PHI_TEMPORARY = _824;   /* for PHI node */
    goto llvm_cbe__2e_loopexit5;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit:
  _839 = _839__PHI_TEMPORARY;
  *(uint32_t*)_821 = _839;
  _840__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _841__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit5;

llvm_cbe__2e_loopexit5:
  _840 = _840__PHI_TEMPORARY;
  _841 = _841__PHI_TEMPORARY;
  _842 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _842.field0 = _840;
  _843 = _842;
  _843.field1 = _841;
  return _843;
}

static const ConstantDoubleTy FPConstant2 = 0xFFF0000000000000ULL;    /* -INF */

static struct l_unnamed_1 _ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv(void* _852) {
  void* _853;
  uint32_t _854;
  void* _855;
  void* _856;
  void* _857;
  void* _858;
  double _859;
  void* _860;
  uint64_t _861;
  void* _862;
  void* _863;
  void* _864;
  void* _865;
  void* _866;
  void* _867;
  void* _868;
  uint64_t _869;
  uint64_t _869__PHI_TEMPORARY;
  uint64_t _870;
  void* _871;
  uint64_t _872;
  uint64_t _873;
  void* _874;
  double _875;
  uint64_t _876;
  void* _877;
  uint64_t _878;
  double _879;
  double _880;
  uint32_t _881;
  double _882;
  double _883;
  double _884;
  double llvm_cbe__2e_ph8;
  double llvm_cbe__2e_ph8__PHI_TEMPORARY;
  uint64_t _885;
  uint32_t llvm_cbe__2e_sink;
  uint32_t llvm_cbe__2e_sink__PHI_TEMPORARY;
  void* _886;
  void* _886__PHI_TEMPORARY;
  uint64_t _887;
  uint64_t _887__PHI_TEMPORARY;
  struct l_unnamed_1 _888;
  struct l_unnamed_1 _889;

  _853 = *(void**)_852;
  _854 = *(uint32_t*)_853;
  if ((_854 == 0u)) {
    goto _890;
  } else {
    _886__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _887__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_890:
  _855 = *(void**)(((&((uint8_t*)_852)[((int64_t)8)])));
  _856 = *(void**)(((&((uint8_t*)_852)[((int64_t)16)])));
  _857 = *(void**)(((&((uint8_t*)_852)[((int64_t)24)])));
  _858 = *(void**)(((&((uint8_t*)_852)[((int64_t)32)])));
  _859 = *(double*)_858;
  _860 = ((&((uint8_t*)_855)[((int64_t)8)]));
  _861 = *(uint64_t*)_860;
  if ((((uint64_t)_861) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _891;
  }

_891:
  if ((_861 == UINT64_C(0))) {
    _886__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _887__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _892;
  }

_892:
  _862 =  /*tail*/ malloc(16);
  if ((_862 == ((void*)/*NULL*/0))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 5;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _893;
  }

_893:
  _863 =  /*tail*/ calloc(1, (_861 << 3));
  if ((_863 == ((void*)/*NULL*/0))) {
    goto _894;
  } else {
    goto _895;
  }

_894:
   /*tail*/ free(_862);
  llvm_cbe__2e_sink__PHI_TEMPORARY = 5;   /* for PHI node */
  goto llvm_cbe__2e_loopexit_2e_sink_2e_split;

_895:
  *(void**)_862 = _863;
  _864 = ((&((uint8_t*)_853)[((int64_t)8)]));
  _865 = *(void**)_864;
  *(void**)(((&((uint8_t*)_862)[((int64_t)8)]))) = _865;
  *(void**)_864 = _862;
  _866 = ((&((uint8_t*)_863)[((int64_t)-8)]));
  _867 = ((&((uint8_t*)_857)[((int64_t)8)]));
  _868 = ((&((uint8_t*)_856)[((int64_t)8)]));
  _869__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _896;

  do {     /* Syntactic loop '' to make GCC happy */
_896:
  _869 = _869__PHI_TEMPORARY;
  _870 = *(uint64_t*)_867;
  if ((((int64_t)_869) > ((int64_t)_870))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _897;
  }

_897:
  _871 = *(void**)_857;
  _872 = *(uint64_t*)(((&((uint8_t*)(((&((uint64_t*)_871)[((int64_t)_869)]))))[((int64_t)-8)])));
  _873 = *(uint64_t*)_868;
  if ((llvm_select_llvm_cbe_bool((((int64_t)_872) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_872) > ((int64_t)_873))))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _898;
  }

_898:
  _874 = *(void**)_856;
  _875 = *(double*)(((&((uint8_t*)(((&((double*)_874)[((int64_t)_872)]))))[((int64_t)-8)])));
  _876 = *(uint64_t*)_860;
  if ((((int64_t)_869) > ((int64_t)_876))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _899;
  }

_899:
  _877 = *(void**)_855;
  _878 = *(uint64_t*)(((&((uint8_t*)(((&((uint64_t*)_877)[((int64_t)_869)]))))[((int64_t)-8)])));
  if ((((int64_t)_878) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto _900;
  } else {
    llvm_cbe__2e_ph8__PHI_TEMPORARY = (*(double*)&FPConstant2);   /* for PHI node */
    goto _901;
  }

_900:
  if ((_878 == UINT64_C(0))) {
    goto _902;
  } else {
    goto _903;
  }

_903:
  if ((llvm_fcmp_olt(_875, 0))) {
    llvm_cbe__2e_sink__PHI_TEMPORARY = 4;   /* for PHI node */
    goto llvm_cbe__2e_loopexit_2e_sink_2e_split;
  } else {
    goto _904;
  }

_904:
  _880 =  /*tail*/ log(_875);
  _881 = *(uint32_t*)_853;
  if ((_881 == 0u)) {
    goto _905;
  } else {
    _886__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _887__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_905:
  _882 = ((double)(uint64_t)_878);
  _883 =  /*tail*/ lgamma((_882 + 1));
  _884 = ((_880 * _882) - _875) - _883;
  llvm_cbe__2e_ph8__PHI_TEMPORARY = _884;   /* for PHI node */
  goto _901;

_902:
  _879 = -(_875);
  llvm_cbe__2e_ph8__PHI_TEMPORARY = _879;   /* for PHI node */
  goto _901;

_901:
  llvm_cbe__2e_ph8 = llvm_cbe__2e_ph8__PHI_TEMPORARY;
  *(double*)(((&((double*)_866)[((int64_t)_869)]))) = (_859 * llvm_cbe__2e_ph8);
  _885 = llvm_add_u64(_869, (((uint64_t)(llvm_cbe_bool)(_869 != _861))));
  if ((_869 != _861)) {
    _869__PHI_TEMPORARY = _885;   /* for PHI node */
    goto _896;
  } else {
    _886__PHI_TEMPORARY = _863;   /* for PHI node */
    _887__PHI_TEMPORARY = _861;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit_2e_sink_2e_split:
  llvm_cbe__2e_sink = llvm_cbe__2e_sink__PHI_TEMPORARY;
  *(uint32_t*)_853 = llvm_cbe__2e_sink;
  _886__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _887__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

llvm_cbe__2e_loopexit:
  _886 = _886__PHI_TEMPORARY;
  _887 = _887__PHI_TEMPORARY;
  _888 = llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0);
  _888.field0 = _886;
  _889 = _888;
  _889.field1 = _887;
  return _889;
}


static struct l_unnamed_2 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE_clEv(void* _906, void* llvm_cbe__27_) {
  void* llvm_cbe__27_ipl;
  void* _907;
  uint32_t _908;
  void* _909;
  uint64_t _910;
  void* llvm_cbe__27_ipl3;
  void* llvm_cbe__27_ipl4;
  void* _911;
  double _912;
  double _913;
  void* llvm_cbe__2e_sroa_2e_6_2e_0;
  void* llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_8_2e_0;
  double llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_0;
  void* llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  double _914;
  double _914__PHI_TEMPORARY;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_2 llvm_cbe__2e_fca_2e_1_2e_insert;

  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _907 = *(void**)_906;
  _908 = *(uint32_t*)_907;
  if ((_908 == 0u)) {
    goto _915;
  } else {
    _914__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _916;
  }

_915:
  _909 = *(void**)(((&((uint8_t*)_906)[((int64_t)8)])));
  _910 = *(uint64_t*)(((&((uint8_t*)_909)[((int64_t)8)])));
  if ((((int64_t)_910) < ((int64_t)UINT64_C(1)))) {
    goto _917;
  } else {
    goto _918;
  }

_917:
  *(uint32_t*)llvm_cbe__27_ipl = 3;
  *(uint32_t*)_907 = 3;
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  _914__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _916;

_918:
  llvm_cbe__27_ipl3 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)])));
  llvm_cbe__27_ipl4 = *(void**)llvm_cbe__27_ipl3;
  _911 = *(void**)_909;
  _912 = *(double*)_911;
  _913 =  /*tail*/ exp(_912);
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _911;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _912;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl4;   /* for PHI node */
  _914__PHI_TEMPORARY = _913;   /* for PHI node */
  goto _916;

_916:
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_0 = llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  _914 = _914__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_2(llvm_ctor_unnamed_3(((void*)/*NULL*/0), 0, 0, ((void*)/*NULL*/0), 0), 0);
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__2e_sroa_2e_0_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = (_908 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_insert.field1 = _914;
  return llvm_cbe__2e_fca_2e_1_2e_insert;
}


static struct l_unnamed_4 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE0_clEv(void* _919, void* llvm_cbe__27_) {
  void* llvm_cbe__27_ipl;
  void* _920;
  uint32_t _921;
  void* llvm_cbe__27_ipl6;
  void* _922;
  void* _923;
  uint64_t _924;
  void* llvm_cbe__27_ipl8_cache_2e_0;
  void* llvm_cbe__27_ipl8_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache_2e_0;
  void* llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  double _925;
  double _925__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  uint64_t _926;
  uint64_t _927;
  uint64_t _928;
  void* _929;
  void* _930;
  void* _931;
  void* _931__PHI_TEMPORARY;
  void* _932;
  void* _932__PHI_TEMPORARY;
  uint64_t _933;
  void* llvm_cbe__27_ipl8;
  void* _934;
  void* _935;
  double _936;
  double _937;
  uint32_t llvm_cbe__2e_pre;
  double _938;
  double _938__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_149;
  void* llvm_cbe__2e_sroa_2e_4_2e_149__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_147;
  void* llvm_cbe__2e_sroa_2e_32_2e_147__PHI_TEMPORARY;
  void* llvm_cbe_calloc_2e_i;
  void* _939;
  uint64_t _940;
  void* llvm_cbe_calloc1_2e_i;
  void* llvm_cbe_calloc2_2e_i;
  void* llvm_cbe__27_ipg_2e_i;
  void* _941;
  void* llvm_cbe__27_ipl_2e_i;
  void* _942;
  double _943;
  double _943__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_148;
  void* llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_146;
  void* llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY;
  llvm_cbe_bool _944;
  llvm_cbe_bool _944__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_0_2e_0_2e_i__PHI_TEMPORARY;
  void* _945;
  void* _945__PHI_TEMPORARY;
  void* _946;
  void* _946__PHI_TEMPORARY;
  uint64_t _947;
  uint64_t _947__PHI_TEMPORARY;
  void* llvm_cbe__27_ipl9;
  void* _948;
  uint32_t _949;
  uint64_t _950;
  void* llvm_cbe__27_ipl12_cache_2e_0;
  void* llvm_cbe__27_ipl12_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache13_2e_0;
  void* llvm_cbe__cache13_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache15_2e_0;
  void* llvm_cbe__cache15_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache17_2e_0;
  void* llvm_cbe__cache17_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv5;
  uint64_t llvm_cbe_iv5__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next6;
  uint64_t _951;
  uint64_t _952;
  uint64_t _953;
  uint64_t _954;
  void* _955;
  void* _956;
  void* _957;
  void* _958;
  void* _959;
  void* _959__PHI_TEMPORARY;
  void* _960;
  void* _960__PHI_TEMPORARY;
  void* _961;
  void* _961__PHI_TEMPORARY;
  void* _962;
  void* _962__PHI_TEMPORARY;
  uint64_t _963;
  uint64_t _964;
  uint64_t _965;
  void* llvm_cbe__27_ipl12;
  void* _966;
  void* _967;
  double _968;
  uint64_t llvm_cbe__2e_sroa_2e_38_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_34_2e_1;
  double llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_2;
  void* llvm_cbe__2e_sroa_2e_32_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_1;
  void* llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_1;
  void* llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_1;
  void* llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_1;
  void* llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_16_2e_1;
  void* llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_14_2e_1;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_14_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_12_2e_1;
  void* llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_1;
  void* llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_1;
  void* llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_1;
  void* llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_2;
  void* llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_44_2e_1;
  void* llvm_cbe__2e_sroa_2e_44_2e_1__PHI_TEMPORARY;
  void* _969;
  void* _969__PHI_TEMPORARY;
  void* _970;
  void* _970__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_38_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_36_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_34_2e_0;
  double llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_0;
  void* llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_0;
  void* llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_0;
  void* llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_0;
  void* llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_0;
  void* llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_16_2e_0;
  void* llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_12_2e_0;
  void* llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_0;
  void* llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_0;
  void* llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0;
  void* llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_0;
  void* llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_44_2e_0;
  void* llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY;
  void* _971;
  void* _971__PHI_TEMPORARY;
  void* _972;
  void* _972__PHI_TEMPORARY;
  uint64_t _973;
  uint64_t _973__PHI_TEMPORARY;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_3_2e_3_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_3_2e_4_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_4_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_4_2e_1_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  struct l_unnamed_4 llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;

  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _920 = *(void**)_919;
  _921 = *(uint32_t*)_920;
  if ((_921 == 0u)) {
    goto _974;
  } else {
    _971__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _972__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _973__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_974:
  llvm_cbe__27_ipl6 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)])));
  _922 = *(void**)(((&((uint8_t*)_919)[((int64_t)8)])));
  _923 = ((&((uint8_t*)_922)[((int64_t)8)]));
  _924 = *(uint64_t*)_923;
  if ((((int64_t)_924) > ((int64_t)UINT64_C(1)))) {
    llvm_cbe__27_ipl8_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
    _925__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_preheader2;
  } else {
    _938__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit4_2e_thread;
  }

  do {     /* Syntactic loop '.preheader2' to make GCC happy */
llvm_cbe__2e_preheader2:
  llvm_cbe__27_ipl8_cache_2e_0 = llvm_cbe__27_ipl8_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache_2e_0 = llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  _925 = _925__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _926 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next);
  if ((((llvm_cbe_iv & 1) == UINT64_C(0)) & (((uint64_t)_926) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i1;
  } else {
    _931__PHI_TEMPORARY = llvm_cbe__cache_2e_0;   /* for PHI node */
    _932__PHI_TEMPORARY = llvm_cbe__27_ipl8_cache_2e_0;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;
  }

llvm_cbe_grow_2e_i1:
  _927 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next, 1);
  _928 = 8 << (llvm_sub_u64(64, _927));
  _929 =  /*tail*/ realloc(llvm_cbe__cache_2e_0, _928);
  _930 =  /*tail*/ realloc(llvm_cbe__27_ipl8_cache_2e_0, _928);
  _931__PHI_TEMPORARY = _929;   /* for PHI node */
  _932__PHI_TEMPORARY = _930;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;

llvm_cbe___enzyme_exponentialallocation_2e_exit2:
  _931 = _931__PHI_TEMPORARY;
  _932 = _932__PHI_TEMPORARY;
  _933 = llvm_add_u64(llvm_cbe_iv, 2);
  if ((((int64_t)_933) > ((int64_t)_924))) {
    llvm_cbe__2e_sroa_2e_32_2e_2__PHI_TEMPORARY = _931;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = _932;   /* for PHI node */
    _969__PHI_TEMPORARY = llvm_cbe__27_ipl;   /* for PHI node */
    _970__PHI_TEMPORARY = _920;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _975;
  }

_975:
  llvm_cbe__27_ipl8 = *(void**)llvm_cbe__27_ipl6;
  *(void**)(((&((void**)_932)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe__27_ipl8;
  _934 = *(void**)_922;
  _935 = ((&((uint8_t*)(((&((double*)_934)[((int64_t)_933)]))))[((int64_t)-8)]));
  *(void**)(((&((void**)_931)[((int64_t)llvm_cbe_iv)]))) = _935;
  _936 = *(double*)_935;
  _937 = _925 + _936;
  if ((_933 == _924)) {
    goto llvm_cbe__2e_loopexit4;
  } else {
    llvm_cbe__27_ipl8_cache_2e_0__PHI_TEMPORARY = _932;   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = _931;   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    _925__PHI_TEMPORARY = _937;   /* for PHI node */
    goto llvm_cbe__2e_preheader2;
  }

  } while (1); /* end of syntactic loop '.preheader2' */
llvm_cbe__2e_loopexit4:
  llvm_cbe__2e_pre = *(uint32_t*)_920;
  if ((llvm_cbe__2e_pre == 0u)) {
    _938__PHI_TEMPORARY = _937;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_149__PHI_TEMPORARY = _932;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_147__PHI_TEMPORARY = _931;   /* for PHI node */
    goto llvm_cbe__2e_loopexit4_2e_thread;
  } else {
    _943__PHI_TEMPORARY = _937;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY = _932;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY = _931;   /* for PHI node */
    _944__PHI_TEMPORARY = 0;   /* for PHI node */
    _945__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _946__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _947__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit;
  }

llvm_cbe__2e_loopexit4_2e_thread:
  _938 = _938__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_149 = llvm_cbe__2e_sroa_2e_4_2e_149__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_147 = llvm_cbe__2e_sroa_2e_32_2e_147__PHI_TEMPORARY;
  if ((((uint64_t)_924) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    goto _976;
  } else {
    goto _977;
  }

_977:
  if ((_924 == UINT64_C(0))) {
    _943__PHI_TEMPORARY = _938;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_149;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_147;   /* for PHI node */
    _944__PHI_TEMPORARY = 1;   /* for PHI node */
    _945__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _946__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _947__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit;
  } else {
    goto llvm_cbe__2e_loopexit_2e_loopexit_2e_i;
  }

llvm_cbe__2e_loopexit_2e_loopexit_2e_i:
  llvm_cbe_calloc_2e_i =  /*tail*/ calloc(1, 16);
  _939 =  /*tail*/ malloc(16);
  _940 = _924 << 3;
  llvm_cbe_calloc1_2e_i =  /*tail*/ calloc(1, _940);
  llvm_cbe_calloc2_2e_i =  /*tail*/ calloc(1, _940);
  *(void**)llvm_cbe_calloc_2e_i = llvm_cbe_calloc1_2e_i;
  *(void**)_939 = llvm_cbe_calloc2_2e_i;
  llvm_cbe__27_ipg_2e_i = ((&((uint8_t*)llvm_cbe__27_ipl)[((int64_t)8)]));
  _941 = ((&((uint8_t*)_920)[((int64_t)8)]));
  llvm_cbe__27_ipl_2e_i = *(void**)llvm_cbe__27_ipg_2e_i;
  _942 = *(void**)_941;
  *(void**)(((&((uint8_t*)llvm_cbe_calloc_2e_i)[((int64_t)8)]))) = llvm_cbe__27_ipl_2e_i;
  *(void**)(((&((uint8_t*)_939)[((int64_t)8)]))) = _942;
  *(void**)llvm_cbe__27_ipg_2e_i = llvm_cbe_calloc_2e_i;
  *(void**)_941 = _939;
  _943__PHI_TEMPORARY = _938;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_149;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_147;   /* for PHI node */
  _944__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY = _939;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY = llvm_cbe_calloc_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = llvm_cbe_calloc2_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_0_2e_i__PHI_TEMPORARY = llvm_cbe_calloc1_2e_i;   /* for PHI node */
  _945__PHI_TEMPORARY = llvm_cbe_calloc1_2e_i;   /* for PHI node */
  _946__PHI_TEMPORARY = llvm_cbe_calloc2_2e_i;   /* for PHI node */
  _947__PHI_TEMPORARY = _924;   /* for PHI node */
  goto llvm_cbe_augmented__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit;

_976:
  *(uint32_t*)llvm_cbe__27_ipl = 2;
  *(uint32_t*)_920 = 2;
  _943__PHI_TEMPORARY = _938;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_149;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_147;   /* for PHI node */
  _944__PHI_TEMPORARY = 1;   /* for PHI node */
  _945__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _946__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _947__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_augmented__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit;

llvm_cbe_augmented__ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2__2e_exit:
  _943 = _943__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_148 = llvm_cbe__2e_sroa_2e_4_2e_148__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_146 = llvm_cbe__2e_sroa_2e_32_2e_146__PHI_TEMPORARY;
  _944 = _944__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0_2e_i = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_0_2e_i = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i__PHI_TEMPORARY;
  _945 = _945__PHI_TEMPORARY;
  _946 = _946__PHI_TEMPORARY;
  _947 = _947__PHI_TEMPORARY;
  llvm_cbe__27_ipl9 = *(void**)llvm_cbe__27_;
  _948 = *(void**)_919;
  _949 = *(uint32_t*)_948;
  if ((_949 == 0u)) {
    goto _978;
  } else {
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _943;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_146;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _924;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _945;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _947;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _946;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _944;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_148;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl6;   /* for PHI node */
    _971__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _972__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _973__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_978:
  _950 = *(uint64_t*)_923;
  if ((((int64_t)_950) < ((int64_t)UINT64_C(2)))) {
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _950;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _943;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_146;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _924;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _945;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _947;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _946;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _944;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_148;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl6;   /* for PHI node */
    _971__PHI_TEMPORARY = _945;   /* for PHI node */
    _972__PHI_TEMPORARY = _946;   /* for PHI node */
    _973__PHI_TEMPORARY = _947;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  } else {
    llvm_cbe__27_ipl12_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache13_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache15_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache17_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe_iv5__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  llvm_cbe__27_ipl12_cache_2e_0 = llvm_cbe__27_ipl12_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache13_2e_0 = llvm_cbe__cache13_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache15_2e_0 = llvm_cbe__cache15_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache17_2e_0 = llvm_cbe__cache17_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv5 = llvm_cbe_iv5__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next6 = llvm_add_u64(llvm_cbe_iv5, 1);
  _951 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next6);
  if ((((llvm_cbe_iv5 & 1) == UINT64_C(0)) & (((uint64_t)_951) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i9;
  } else {
    _959__PHI_TEMPORARY = llvm_cbe__cache13_2e_0;   /* for PHI node */
    _960__PHI_TEMPORARY = llvm_cbe__cache17_2e_0;   /* for PHI node */
    _961__PHI_TEMPORARY = llvm_cbe__cache15_2e_0;   /* for PHI node */
    _962__PHI_TEMPORARY = llvm_cbe__27_ipl12_cache_2e_0;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit10;
  }

llvm_cbe_grow_2e_i9:
  _952 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next6, 1);
  _953 = llvm_sub_u64(64, _952);
  _954 = 8 << _953;
  _955 =  /*tail*/ realloc(llvm_cbe__cache17_2e_0, _954);
  _956 =  /*tail*/ realloc(llvm_cbe__cache15_2e_0, _954);
  _957 =  /*tail*/ realloc(llvm_cbe__cache13_2e_0, (1 << _953));
  _958 =  /*tail*/ realloc(llvm_cbe__27_ipl12_cache_2e_0, _954);
  _959__PHI_TEMPORARY = _957;   /* for PHI node */
  _960__PHI_TEMPORARY = _955;   /* for PHI node */
  _961__PHI_TEMPORARY = _956;   /* for PHI node */
  _962__PHI_TEMPORARY = _958;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit10;

llvm_cbe___enzyme_exponentialallocation_2e_exit10:
  _959 = _959__PHI_TEMPORARY;
  _960 = _960__PHI_TEMPORARY;
  _961 = _961__PHI_TEMPORARY;
  _962 = _962__PHI_TEMPORARY;
  _963 = llvm_add_u64(llvm_cbe_iv5, 2);
  _964 = *(uint64_t*)_923;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_959)[((int64_t)llvm_cbe_iv5)]))) = (((int64_t)_963) > ((int64_t)_964));
  if ((((int64_t)_963) > ((int64_t)_964))) {
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _950;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _943;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_146;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _959;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _961;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _962;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = _945;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _947;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY = _946;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_1__PHI_TEMPORARY = _944;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_148;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_44_2e_1__PHI_TEMPORARY = _960;   /* for PHI node */
    _969__PHI_TEMPORARY = llvm_cbe__27_ipl9;   /* for PHI node */
    _970__PHI_TEMPORARY = _948;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _979;
  }

_979:
  _965 = llvm_sub_u64(_950, _963);
  if ((((int64_t)_965) < ((int64_t)_947))) {
    goto _980;
  } else {
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _950;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _943;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_146;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _959;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _961;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _962;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = _945;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _947;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY = _946;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_1__PHI_TEMPORARY = _944;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_148;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_44_2e_1__PHI_TEMPORARY = _960;   /* for PHI node */
    _969__PHI_TEMPORARY = llvm_cbe__27_ipl9;   /* for PHI node */
    _970__PHI_TEMPORARY = _948;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_980:
  llvm_cbe__27_ipl12 = *(void**)llvm_cbe__27_ipl6;
  _966 = *(void**)_922;
  _967 = ((&((uint8_t*)(((&((double*)_966)[((int64_t)_963)]))))[((int64_t)-8)]));
  _968 = *(double*)_967;
  *(double*)(((&((double*)_946)[((int64_t)_965)]))) = (_968 / _943);
  *(double*)(((&((double*)_960)[((int64_t)llvm_cbe_iv5)]))) = _968;
  *(void**)(((&((void**)_961)[((int64_t)llvm_cbe_iv5)]))) = _967;
  *(void**)(((&((void**)_962)[((int64_t)llvm_cbe_iv5)]))) = llvm_cbe__27_ipl12;
  if ((_963 == _950)) {
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _950;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _943;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_146;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _924;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _959;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _961;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _962;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _945;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _947;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _946;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _944;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_148;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl6;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _960;   /* for PHI node */
    _971__PHI_TEMPORARY = _945;   /* for PHI node */
    _972__PHI_TEMPORARY = _946;   /* for PHI node */
    _973__PHI_TEMPORARY = _947;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  } else {
    llvm_cbe__27_ipl12_cache_2e_0__PHI_TEMPORARY = _962;   /* for PHI node */
    llvm_cbe__cache13_2e_0__PHI_TEMPORARY = _959;   /* for PHI node */
    llvm_cbe__cache15_2e_0__PHI_TEMPORARY = _961;   /* for PHI node */
    llvm_cbe__cache17_2e_0__PHI_TEMPORARY = _960;   /* for PHI node */
    llvm_cbe_iv5__PHI_TEMPORARY = llvm_cbe_iv_2e_next6;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  } while (1); /* end of syntactic loop '.preheader' */
llvm_cbe__2e_loopexit:
  llvm_cbe__2e_sroa_2e_38_2e_1 = llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_1 = llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_2 = llvm_cbe__2e_sroa_2e_32_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_40_2e_1 = llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_1 = llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_1 = llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_1 = llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_1 = llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_1 = llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_1 = llvm_cbe__2e_sroa_2e_14_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_1 = llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_1 = llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_1 = llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_1 = llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_2 = llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_44_2e_1 = llvm_cbe__2e_sroa_2e_44_2e_1__PHI_TEMPORARY;
  _969 = _969__PHI_TEMPORARY;
  _970 = _970__PHI_TEMPORARY;
  *(uint32_t*)_969 = 3;
  *(uint32_t*)_970 = 3;
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_38_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_34_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_2;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _924;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_40_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_42_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_18_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_16_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_14_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_12_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_10_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl6;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_44_2e_1;   /* for PHI node */
  _971__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _972__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _973__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit1;

llvm_cbe__2e_loopexit1:
  llvm_cbe__2e_sroa_2e_38_2e_0 = llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_36_2e_0 = llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_0 = llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_0 = llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_0 = llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_40_2e_0 = llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_0 = llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_0 = llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_0 = llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_0 = llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0 = llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_44_2e_0 = llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY;
  _971 = _971__PHI_TEMPORARY;
  _972 = _972__PHI_TEMPORARY;
  _973 = _973__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_4(llvm_ctor_unnamed_5(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), llvm_ctor_unnamed_19(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, 0, ((void*)/*NULL*/0), 0, 0, 0, ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0)), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0));
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__27_ipl;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = llvm_cbe__2e_sroa_2e_2_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert.field0.field3.field0 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert.field0.field3.field1 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert.field0.field3.field2 = llvm_cbe__2e_sroa_2e_10_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_3_2e_insert.field0.field3.field3 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_4_2e_insert.field0.field3.field4 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_0_2e_insert.field0.field4.field0 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_1_2e_insert.field0.field4.field1 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert.field0.field5.field0 = llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert.field0.field5.field1 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = llvm_cbe__2e_sroa_2e_24_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = _920;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = (_921 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_30_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert.field0.field10 = llvm_cbe__2e_sroa_2e_32_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert = llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert.field0.field11 = llvm_cbe__2e_sroa_2e_34_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert = llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert.field0.field12 = llvm_cbe__2e_sroa_2e_36_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert = llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert.field0.field13 = llvm_cbe__2e_sroa_2e_38_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert = llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert.field0.field14 = llvm_cbe__2e_sroa_2e_40_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert = llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert.field0.field15 = llvm_cbe__2e_sroa_2e_42_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert = llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert.field0.field16 = llvm_cbe__2e_sroa_2e_44_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert.field1.field0 = _972;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert = llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert.field1.field1 = _973;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert = llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert.field2.field0 = _971;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert = llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert.field2.field1 = _973;
  return llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;
}


static struct l_unnamed_6 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE1_clEv(void* _981, void* llvm_cbe__27_) {
  void* llvm_cbe_calloc;
  void* _982;
  void* llvm_cbe__27_ipl;
  void* _983;
  uint32_t _984;
  void* llvm_cbe__27_ipl12;
  void* _985;
  void* _986;
  double _987;
  void* _988;
  double _989;
  void* _990;
  uint64_t _991;
  void* _992;
  uint64_t _993;
  uint64_t _994;
  void* llvm_cbe__27_ipl14_cache_2e_0;
  void* llvm_cbe__27_ipl14_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache_2e_0;
  void* llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  double _995;
  double _995__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  uint64_t _996;
  uint64_t _997;
  uint64_t _998;
  void* _999;
  void* _1000;
  void* _1001;
  void* _1001__PHI_TEMPORARY;
  void* _1002;
  void* _1002__PHI_TEMPORARY;
  uint64_t _1003;
  void* llvm_cbe__27_ipl14;
  void* _1004;
  void* _1005;
  double _1006;
  double _1007;
  void* llvm_cbe__2e_sroa_2e_24_2e_1;
  void* llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_1;
  void* llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  double _1008;
  double _1008__PHI_TEMPORARY;
  double _1009;
  void* llvm_cbe_malloc_2e_i;
  void* llvm_cbe_malloc7_2e_i;
  double _1010;
  void* llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;
  void* llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  double _1011;
  double _1011__PHI_TEMPORARY;
  void* llvm_cbe__27_ipl15;
  void* _1012;
  uint32_t _1013;
  double _1014;
  uint64_t _1015;
  uint64_t _1016;
  double _1017;
  double _1018;
  double _1018__PHI_TEMPORARY;
  double _1019;
  double _1019__PHI_TEMPORARY;
  double _1020;
  double _1021;
  double _1022;
  void* llvm_cbe__27_ipl16_cache_2e_0;
  void* llvm_cbe__27_ipl16_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache20_2e_0;
  void* llvm_cbe__cache20_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache22_2e_0;
  void* llvm_cbe__cache22_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache24_2e_0;
  void* llvm_cbe__cache24_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache26_2e_0;
  void* llvm_cbe__cache26_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache29_2e_0;
  void* llvm_cbe__cache29_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache32_2e_0;
  void* llvm_cbe__cache32_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv6;
  uint64_t llvm_cbe_iv6__PHI_TEMPORARY;
  double _1023;
  double _1023__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next7;
  uint64_t _1024;
  uint64_t _1025;
  uint64_t _1026;
  void* _1027;
  void* _1028;
  void* _1029;
  void* _1030;
  void* _1031;
  void* _1032;
  void* _1033;
  void* _1034;
  void* _1034__PHI_TEMPORARY;
  void* _1035;
  void* _1035__PHI_TEMPORARY;
  void* _1036;
  void* _1036__PHI_TEMPORARY;
  void* _1037;
  void* _1037__PHI_TEMPORARY;
  void* _1038;
  void* _1038__PHI_TEMPORARY;
  void* _1039;
  void* _1039__PHI_TEMPORARY;
  void* _1040;
  void* _1040__PHI_TEMPORARY;
  double _1041;
  void* _1042;
  void* _1043;
  void* _1044;
  void* _1045;
  uint64_t llvm_cbe_iv8;
  uint64_t llvm_cbe_iv8__PHI_TEMPORARY;
  double _1046;
  double _1046__PHI_TEMPORARY;
  double _1047;
  double _1047__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next9;
  uint64_t _1048;
  void* _1049;
  void* _1050;
  uint64_t _1051;
  uint64_t _1052;
  void* _1053;
  void* _1054;
  uint64_t _1055;
  void* _1056;
  void* _1057;
  void* _1058;
  void* _1059;
  void* _1060;
  void* _1061;
  void* _1061__PHI_TEMPORARY;
  uint64_t _1062;
  void* llvm_cbe__27_ipl16;
  void* _1063;
  void* _1064;
  void* _1065;
  double _1066;
  void* _1067;
  double _1068;
  double _1069;
  uint32_t _1070;
  void* _1071;
  double _1072;
  double _1073;
  double _1074;
  void* llvm_cbe__2e_sroa_2e_36_2e_1;
  void* llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_34_2e_1;
  void* llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_1;
  void* llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_26_2e_1;
  double llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_2;
  void* llvm_cbe__2e_sroa_2e_24_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_38_2e_1;
  void* llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_12_2e_1;
  void* llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_1;
  void* llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_1;
  void* llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_6_2e_1;
  double llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_2;
  void* llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_1;
  void* llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_1;
  void* llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  void* _1075;
  void* _1075__PHI_TEMPORARY;
  void* _1076;
  void* _1076__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_36_2e_0;
  void* llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_34_2e_0;
  void* llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_0;
  void* llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_28_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_26_2e_0;
  double llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_0;
  void* llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_20_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_18_2e_0;
  double llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_16_2e_0;
  double llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_38_2e_0;
  void* llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_12_2e_0;
  void* llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_0;
  void* llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_6_2e_0;
  double llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0;
  void* llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_0;
  void* llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_0;
  void* llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  double _1077;
  double _1077__PHI_TEMPORARY;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  struct l_unnamed_6 llvm_cbe__2e_fca_2e_1_2e_insert;

  llvm_cbe_calloc =  /*tail*/ calloc(1, 16);
  _982 =  /*tail*/ malloc(16);
  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _983 = *(void**)_981;
  _984 = *(uint32_t*)_983;
  if ((_984 == 0u)) {
    goto _1078;
  } else {
    _1077__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_1078:
  llvm_cbe__27_ipl12 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)])));
  _985 = *(void**)(((&((uint8_t*)_981)[((int64_t)8)])));
  _986 = *(void**)(((&((uint8_t*)_981)[((int64_t)16)])));
  _987 = *(double*)_986;
  _988 = *(void**)(((&((uint8_t*)_981)[((int64_t)24)])));
  _989 = *(double*)_988;
  _990 = *(void**)(((&((uint8_t*)_981)[((int64_t)32)])));
  _991 = *(uint64_t*)_990;
  _992 = ((&((uint8_t*)_985)[((int64_t)8)]));
  _993 = *(uint64_t*)_992;
  _994 = llvm_add_u64(_993, -1);
  if ((((int64_t)_994) > ((int64_t)UINT64_C(18446744073709551615)))) {
    llvm_cbe__27_ipl14_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
    _995__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  } else {
    _1008__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit5;
  }

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  llvm_cbe__27_ipl14_cache_2e_0 = llvm_cbe__27_ipl14_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache_2e_0 = llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  _995 = _995__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _996 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next);
  if ((((llvm_cbe_iv & 1) == UINT64_C(0)) & (((uint64_t)_996) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i1;
  } else {
    _1001__PHI_TEMPORARY = llvm_cbe__cache_2e_0;   /* for PHI node */
    _1002__PHI_TEMPORARY = llvm_cbe__27_ipl14_cache_2e_0;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;
  }

llvm_cbe_grow_2e_i1:
  _997 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next, 1);
  _998 = 8 << (llvm_sub_u64(64, _997));
  _999 =  /*tail*/ realloc(llvm_cbe__cache_2e_0, _998);
  _1000 =  /*tail*/ realloc(llvm_cbe__27_ipl14_cache_2e_0, _998);
  _1001__PHI_TEMPORARY = _999;   /* for PHI node */
  _1002__PHI_TEMPORARY = _1000;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;

llvm_cbe___enzyme_exponentialallocation_2e_exit2:
  _1001 = _1001__PHI_TEMPORARY;
  _1002 = _1002__PHI_TEMPORARY;
  _1003 = llvm_sub_u64(_993, llvm_cbe_iv);
  if ((((int64_t)_1003) < ((int64_t)UINT64_C(1)))) {
    llvm_cbe__2e_sroa_2e_24_2e_2__PHI_TEMPORARY = _1001;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = _1002;   /* for PHI node */
    _1075__PHI_TEMPORARY = llvm_cbe__27_ipl;   /* for PHI node */
    _1076__PHI_TEMPORARY = _983;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1079;
  }

_1079:
  llvm_cbe__27_ipl14 = *(void**)llvm_cbe__27_ipl12;
  *(void**)(((&((void**)_1002)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe__27_ipl14;
  _1004 = *(void**)_985;
  _1005 = ((&((uint8_t*)(((&((double*)_1004)[((int64_t)_1003)]))))[((int64_t)-8)]));
  *(void**)(((&((void**)_1001)[((int64_t)llvm_cbe_iv)]))) = _1005;
  _1006 = *(double*)_1005;
  _1007 = _995 + (_1006 * (((double)(uint64_t)llvm_cbe_iv)));
  if ((llvm_cbe_iv == _994)) {
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1001;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = _1002;   /* for PHI node */
    _1008__PHI_TEMPORARY = _1007;   /* for PHI node */
    goto llvm_cbe__2e_loopexit5;
  } else {
    llvm_cbe__27_ipl14_cache_2e_0__PHI_TEMPORARY = _1002;   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = _1001;   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    _995__PHI_TEMPORARY = _1007;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  } while (1); /* end of syntactic loop '.preheader' */
llvm_cbe__2e_loopexit5:
  llvm_cbe__2e_sroa_2e_24_2e_1 = llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_1 = llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  _1008 = _1008__PHI_TEMPORARY;
  _1009 = (_987 + -1) / (_987 * _1008);
  *(double*)_982 = _1009;
  *(double*)(((&((uint8_t*)_982)[((int64_t)8)]))) = -1;
  if ((llvm_fcmp_uno(_1009, 0))) {
    _1011__PHI_TEMPORARY = _1009;   /* for PHI node */
    goto llvm_cbe_augmented__ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E_2e_exit;
  } else {
    goto _1080;
  }

_1080:
  llvm_cbe_malloc_2e_i =  /*tail*/ malloc(16);
  llvm_cbe_malloc7_2e_i =  /*tail*/ malloc(16);
  *(double*)llvm_cbe_malloc7_2e_i = _1009;
  *(double*)llvm_cbe_malloc_2e_i = -1;
  _1010 = llvm_select_f64((llvm_fcmp_olt(_1009, -1)), -1, _1009);
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = llvm_cbe_malloc7_2e_i;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY = llvm_cbe_malloc_2e_i;   /* for PHI node */
  _1011__PHI_TEMPORARY = _1010;   /* for PHI node */
  goto llvm_cbe_augmented__ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E_2e_exit;

llvm_cbe_augmented__ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E_2e_exit:
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  _1011 = _1011__PHI_TEMPORARY;
  llvm_cbe__27_ipl15 = *(void**)llvm_cbe__27_;
  _1012 = *(void**)_981;
  _1013 = *(uint32_t*)_1012;
  if ((_1013 == 0u)) {
    goto _1081;
  } else {
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1008;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _993;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _991;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _989;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _987;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _1009;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
    _1077__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_1081:
  _1014 =  /*tail*/ llvm_OC_fabs_OC_f64((_989 + 1));
  if ((llvm_select_llvm_cbe_bool((((int64_t)_991) > ((int64_t)UINT64_C(0))), (llvm_fcmp_ogt(_1014, _989)), 0))) {
    goto _1082;
  } else {
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1008;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _993;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _991;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _989;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _987;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _1009;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
    _1077__PHI_TEMPORARY = _1011;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_1082:
  _1015 = *(uint64_t*)_992;
  _1016 = llvm_add_u64(_1015, -1);
  _1017 = -(_987);
  llvm_cbe__27_ipl16_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache20_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache22_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache24_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache26_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache29_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache32_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv6__PHI_TEMPORARY = 0;   /* for PHI node */
  _1023__PHI_TEMPORARY = _1011;   /* for PHI node */
  goto _1083;

  do {     /* Syntactic loop '' to make GCC happy */
_1083:
  llvm_cbe__27_ipl16_cache_2e_0 = llvm_cbe__27_ipl16_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache20_2e_0 = llvm_cbe__cache20_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache22_2e_0 = llvm_cbe__cache22_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache24_2e_0 = llvm_cbe__cache24_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache26_2e_0 = llvm_cbe__cache26_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache29_2e_0 = llvm_cbe__cache29_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache32_2e_0 = llvm_cbe__cache32_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv6 = llvm_cbe_iv6__PHI_TEMPORARY;
  _1023 = _1023__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next7 = llvm_add_u64(llvm_cbe_iv6, 1);
  _1024 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next7);
  if ((((llvm_cbe_iv6 & 1) == UINT64_C(0)) & (((uint64_t)_1024) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i15;
  } else {
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit14;
  }

llvm_cbe___enzyme_exponentialallocation_2e_exit14:
  *(double*)(((&((double*)llvm_cbe__cache24_2e_0)[((int64_t)llvm_cbe_iv6)]))) = _1023;
  _1034__PHI_TEMPORARY = llvm_cbe__cache20_2e_0;   /* for PHI node */
  _1035__PHI_TEMPORARY = llvm_cbe__cache24_2e_0;   /* for PHI node */
  _1036__PHI_TEMPORARY = llvm_cbe__cache29_2e_0;   /* for PHI node */
  _1037__PHI_TEMPORARY = llvm_cbe__cache32_2e_0;   /* for PHI node */
  _1038__PHI_TEMPORARY = llvm_cbe__cache26_2e_0;   /* for PHI node */
  _1039__PHI_TEMPORARY = llvm_cbe__cache22_2e_0;   /* for PHI node */
  _1040__PHI_TEMPORARY = llvm_cbe__27_ipl16_cache_2e_0;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit16;

llvm_cbe_grow_2e_i15:
  _1025 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next7, 1);
  _1026 = 8 << (llvm_sub_u64(64, _1025));
  _1027 =  /*tail*/ realloc(llvm_cbe__cache32_2e_0, _1026);
  _1028 =  /*tail*/ realloc(llvm_cbe__cache29_2e_0, _1026);
  _1029 =  /*tail*/ realloc(llvm_cbe__cache26_2e_0, _1026);
  _1030 =  /*tail*/ realloc(llvm_cbe__cache24_2e_0, _1026);
  *(double*)(((&((double*)_1030)[((int64_t)llvm_cbe_iv6)]))) = _1023;
  _1031 =  /*tail*/ realloc(llvm_cbe__cache22_2e_0, _1026);
  _1032 =  /*tail*/ realloc(llvm_cbe__cache20_2e_0, _1026);
  _1033 =  /*tail*/ realloc(llvm_cbe__27_ipl16_cache_2e_0, _1026);
  _1034__PHI_TEMPORARY = _1032;   /* for PHI node */
  _1035__PHI_TEMPORARY = _1030;   /* for PHI node */
  _1036__PHI_TEMPORARY = _1028;   /* for PHI node */
  _1037__PHI_TEMPORARY = _1027;   /* for PHI node */
  _1038__PHI_TEMPORARY = _1029;   /* for PHI node */
  _1039__PHI_TEMPORARY = _1031;   /* for PHI node */
  _1040__PHI_TEMPORARY = _1033;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit16;

llvm_cbe___enzyme_exponentialallocation_2e_exit16:
  _1034 = _1034__PHI_TEMPORARY;
  _1035 = _1035__PHI_TEMPORARY;
  _1036 = _1036__PHI_TEMPORARY;
  _1037 = _1037__PHI_TEMPORARY;
  _1038 = _1038__PHI_TEMPORARY;
  _1039 = _1039__PHI_TEMPORARY;
  _1040 = _1040__PHI_TEMPORARY;
  if ((((int64_t)_1016) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto _1084;
  } else {
    _1018__PHI_TEMPORARY = 0;   /* for PHI node */
    _1019__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit2;
  }

_1084:
  _1041 = -(_1023);
  _1042 = ((&((void**)_1040)[((int64_t)llvm_cbe_iv6)]));
  *(void**)_1042 = ((void*)/*NULL*/0);
  _1043 = ((&((void**)_1038)[((int64_t)llvm_cbe_iv6)]));
  *(void**)_1043 = ((void*)/*NULL*/0);
  _1044 = ((&((void**)_1036)[((int64_t)llvm_cbe_iv6)]));
  *(void**)_1044 = ((void*)/*NULL*/0);
  _1045 = ((&((void**)_1037)[((int64_t)llvm_cbe_iv6)]));
  *(void**)_1045 = ((void*)/*NULL*/0);
  llvm_cbe_iv8__PHI_TEMPORARY = 0;   /* for PHI node */
  _1046__PHI_TEMPORARY = 0;   /* for PHI node */
  _1047__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _1085;

  do {     /* Syntactic loop '' to make GCC happy */
_1085:
  llvm_cbe_iv8 = llvm_cbe_iv8__PHI_TEMPORARY;
  _1046 = _1046__PHI_TEMPORARY;
  _1047 = _1047__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next9 = llvm_add_u64(llvm_cbe_iv8, 1);
  _1048 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next9);
  if ((((llvm_cbe_iv8 & 1) == UINT64_C(0)) & (((uint64_t)_1048) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i23;
  } else {
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit22;
  }

llvm_cbe___enzyme_exponentialallocation_2e_exit22:
  _1049 = *(void**)_1042;
  _1061__PHI_TEMPORARY = _1049;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit24;

llvm_cbe_grow_2e_i23:
  _1050 = *(void**)_1045;
  _1051 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next9, 1);
  _1052 = llvm_sub_u64(64, _1051);
  _1053 =  /*tail*/ realloc(_1050, (1 << _1052));
  __UNALIGNED_LOAD__(void*, 1, _1045) = _1053;
  _1054 = *(void**)_1044;
  _1055 = 8 << _1052;
  _1056 =  /*tail*/ realloc(_1054, _1055);
  *(void**)_1044 = _1056;
  _1057 = *(void**)_1043;
  _1058 =  /*tail*/ realloc(_1057, _1055);
  *(void**)_1043 = _1058;
  _1059 = *(void**)_1042;
  _1060 =  /*tail*/ realloc(_1059, _1055);
  _1061__PHI_TEMPORARY = _1060;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit24;

llvm_cbe___enzyme_exponentialallocation_2e_exit24:
  _1061 = _1061__PHI_TEMPORARY;
  *(void**)_1042 = _1061;
  _1062 = llvm_sub_u64(_1015, llvm_cbe_iv8);
  if ((((int64_t)_1062) < ((int64_t)UINT64_C(1)))) {
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1035;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1039;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1034;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1015;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1008;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1038;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY = _1040;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = _1009;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1036;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1037;   /* for PHI node */
    _1075__PHI_TEMPORARY = llvm_cbe__27_ipl15;   /* for PHI node */
    _1076__PHI_TEMPORARY = _1012;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1086;
  }

_1086:
  llvm_cbe__27_ipl16 = *(void**)llvm_cbe__27_ipl12;
  *(void**)(((&((void**)_1061)[((int64_t)llvm_cbe_iv8)]))) = llvm_cbe__27_ipl16;
  _1063 = *(void**)_985;
  _1064 = ((&((uint8_t*)(((&((double*)_1063)[((int64_t)_1062)]))))[((int64_t)-8)]));
  _1065 = *(void**)_1043;
  *(void**)(((&((void**)_1065)[((int64_t)llvm_cbe_iv8)]))) = _1064;
  _1066 = *(double*)_1064;
  _1067 = *(void**)_1044;
  *(double*)(((&((double*)_1067)[((int64_t)llvm_cbe_iv8)]))) = _1066;
  _1068 = ((double)(uint64_t)llvm_cbe_iv8);
  _1069 =  /*tail*/ exp((_1041 * _1068));
  _1070 = *(uint32_t*)_1012;
  _1071 = *(void**)_1045;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1071)[((int64_t)llvm_cbe_iv8)]))) = (_1070 == 0u);
  if ((_1070 == 0u)) {
    goto _1087;
  } else {
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1035;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1039;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1034;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1015;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1008;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _993;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _991;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _989;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _987;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1038;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1040;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _1009;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1036;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1037;   /* for PHI node */
    _1077__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_1087:
  _1072 = _1066 * _1069;
  _1073 = _1047 + (_1072 * _1068);
  _1074 = _1046 + _1072;
  if ((llvm_cbe_iv8 == _1016)) {
    _1018__PHI_TEMPORARY = _1073;   /* for PHI node */
    _1019__PHI_TEMPORARY = _1074;   /* for PHI node */
    goto llvm_cbe__2e_loopexit2;
  } else {
    llvm_cbe_iv8__PHI_TEMPORARY = llvm_cbe_iv_2e_next9;   /* for PHI node */
    _1046__PHI_TEMPORARY = _1074;   /* for PHI node */
    _1047__PHI_TEMPORARY = _1073;   /* for PHI node */
    goto _1085;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit2:
  _1018 = _1018__PHI_TEMPORARY;
  _1019 = _1019__PHI_TEMPORARY;
  *(double*)(((&((double*)_1034)[((int64_t)llvm_cbe_iv6)]))) = _1018;
  *(double*)(((&((double*)_1039)[((int64_t)llvm_cbe_iv6)]))) = _1019;
  _1020 = ((_987 * _1019) + -1) / (_1018 * _1017);
  _1021 = _1023 - _1020;
  _1022 =  /*tail*/ llvm_OC_fabs_OC_f64(_1020);
  if ((llvm_select_llvm_cbe_bool((((int64_t)llvm_cbe_iv_2e_next7) < ((int64_t)_991)), (llvm_fcmp_ogt(_1022, _989)), 0))) {
    llvm_cbe__27_ipl16_cache_2e_0__PHI_TEMPORARY = _1040;   /* for PHI node */
    llvm_cbe__cache20_2e_0__PHI_TEMPORARY = _1034;   /* for PHI node */
    llvm_cbe__cache22_2e_0__PHI_TEMPORARY = _1039;   /* for PHI node */
    llvm_cbe__cache24_2e_0__PHI_TEMPORARY = _1035;   /* for PHI node */
    llvm_cbe__cache26_2e_0__PHI_TEMPORARY = _1038;   /* for PHI node */
    llvm_cbe__cache29_2e_0__PHI_TEMPORARY = _1036;   /* for PHI node */
    llvm_cbe__cache32_2e_0__PHI_TEMPORARY = _1037;   /* for PHI node */
    llvm_cbe_iv6__PHI_TEMPORARY = llvm_cbe_iv_2e_next7;   /* for PHI node */
    _1023__PHI_TEMPORARY = _1021;   /* for PHI node */
    goto _1083;
  } else {
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1035;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1039;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1034;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1015;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1008;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _993;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _991;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _989;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _987;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1038;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1040;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _1009;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1036;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1037;   /* for PHI node */
    _1077__PHI_TEMPORARY = _1021;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit:
  llvm_cbe__2e_sroa_2e_36_2e_1 = llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_1 = llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_1 = llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_1 = llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_26_2e_1 = llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_2 = llvm_cbe__2e_sroa_2e_24_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_38_2e_1 = llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_1 = llvm_cbe__2e_sroa_2e_12_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_1 = llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_1 = llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_1 = llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_2 = llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_40_2e_1 = llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_1 = llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  _1075 = _1075__PHI_TEMPORARY;
  _1076 = _1076__PHI_TEMPORARY;
  *(uint32_t*)_1075 = 3;
  *(uint32_t*)_1076 = 3;
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_36_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_34_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_30_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_26_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_2;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _993;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _991;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _989;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _987;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_38_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_12_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_10_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_40_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_42_2e_1;   /* for PHI node */
  _1077__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit1;

llvm_cbe__2e_loopexit1:
  llvm_cbe__2e_sroa_2e_36_2e_0 = llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_0 = llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_0 = llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_0 = llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_28_2e_0 = llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_26_2e_0 = llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_0 = llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_22_2e_0 = llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_0 = llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_38_2e_0 = llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_0 = llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_40_2e_0 = llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_0 = llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  _1077 = _1077__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_6(llvm_ctor_unnamed_7(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), llvm_ctor_unnamed_20(0, ((void*)/*NULL*/0), ((void*)/*NULL*/0)), ((void*)/*NULL*/0), 0, 0, 0, 0, 0, ((void*)/*NULL*/0), 0, 0, 0, ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0)), 0);
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe_calloc;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = _982;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert.field0.field3.field0 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert.field0.field3.field1 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert.field0.field3.field2 = llvm_cbe__2e_sroa_2e_10_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert.field0.field5 = (_984 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_22_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert.field0.field10 = llvm_cbe__2e_sroa_2e_24_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert = llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert.field0.field11 = llvm_cbe__2e_sroa_2e_26_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert = llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert.field0.field12 = llvm_cbe__2e_sroa_2e_28_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert = llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert.field0.field13 = llvm_cbe__2e_sroa_2e_30_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert = llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert.field0.field14 = llvm_cbe__2e_sroa_2e_32_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert = llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert.field0.field15 = llvm_cbe__2e_sroa_2e_34_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert = llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert.field0.field16 = llvm_cbe__2e_sroa_2e_36_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert = llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert.field0.field17 = llvm_cbe__2e_sroa_2e_38_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert = llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert.field0.field18 = llvm_cbe__2e_sroa_2e_40_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert = llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert.field0.field19 = llvm_cbe__2e_sroa_2e_42_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_insert.field1 = _1077;
  return llvm_cbe__2e_fca_2e_1_2e_insert;
}


static struct l_unnamed_8 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE2_clEv(void* _1088, void* llvm_cbe__27_) {
  void* llvm_cbe__27_mi;
  void* _1089;
  void* _1090;
  void* llvm_cbe__27_ipl;
  void* _1091;
  uint32_t _1092;
  void* _1093;
  void* _1094;
  uint64_t _1095;
  uint64_t _1096;
  uint64_t _1097;
  void* llvm_cbe__2e_pre;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  double _1098;
  double _1098__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  uint64_t _1099;
  double _1100;
  double _1101;
  double _1101__PHI_TEMPORARY;
  double _1102;
  double _1103;
  double _1104;
  uint32_t _1105;
  llvmBitCastUnion _1106__BITCAST_TEMPORARY;
  double _1107;
  double _1108;
  uint64_t llvm_cbe__2e_sroa_2e_8_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_12_2e_0;
  double llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_14_2e_0;
  double llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  double _1109;
  double _1109__PHI_TEMPORARY;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_5_2e_2_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_5_2e_3_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_8 llvm_cbe__2e_fca_2e_1_2e_insert;

  llvm_cbe__27_mi =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi) = 0;
  _1089 =  /*tail*/ malloc(8);
  _1090 =  /*tail*/ malloc(8);
  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _1091 = *(void**)_1088;
  _1092 = *(uint32_t*)_1091;
  if ((_1092 == 0u)) {
    goto _1110;
  } else {
    _1109__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  }

_1110:
  _1093 = *(void**)(((&((uint8_t*)_1088)[((int64_t)8)])));
  _1094 = *(void**)(((&((uint8_t*)_1088)[((int64_t)16)])));
  _1095 = *(uint64_t*)_1094;
  _1096 = *(uint64_t*)(((&((uint8_t*)_1093)[((int64_t)8)])));
  _1097 =  /*tail*/ llvm_OC_smin_OC_i64(_1095, _1096);
  *(uint64_t*)_1090 = _1097;
  if ((((int64_t)_1097) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit;
  } else {
    goto llvm_cbe__2e_preheader_2e_preheader;
  }

llvm_cbe__2e_preheader_2e_preheader:
  if ((((uint64_t)_1096) > ((uint64_t)(llvm_add_u64(_1097, -1))))) {
    goto llvm_cbe__2e_preheader_2e_preheader_2e_split;
  } else {
    goto _1111;
  }

llvm_cbe__2e_preheader_2e_preheader_2e_split:
  llvm_cbe__2e_pre = *(void**)_1093;
  llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
  _1098__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_preheader;

  do {     /* Syntactic loop '.preheader' to make GCC happy */
llvm_cbe__2e_preheader:
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  _1098 = _1098__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _1099 = *(uint64_t*)(((&((uint64_t*)llvm_cbe__2e_pre)[((int64_t)llvm_cbe_iv)])));
  _1100 = _1098 + (((double)(int64_t)_1099));
  if ((llvm_cbe_iv_2e_next == _1097)) {
    goto llvm_cbe__2e_loopexit_2e_thread;
  } else {
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    _1098__PHI_TEMPORARY = _1100;   /* for PHI node */
    goto llvm_cbe__2e_preheader;
  }

  } while (1); /* end of syntactic loop '.preheader' */
_1111:
  *(uint32_t*)llvm_cbe__27_ipl = 3;
  *(uint32_t*)_1091 = 3;
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1097;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
  _1109__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

llvm_cbe__2e_loopexit_2e_thread:
  *(double*)_1089 = _1100;
  _1101__PHI_TEMPORARY = _1100;   /* for PHI node */
  goto _1112;

llvm_cbe__2e_loopexit:
  *(double*)_1089 = 0;
  if ((_1097 == UINT64_C(0))) {
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
    _1109__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  } else {
    _1101__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _1112;
  }

_1112:
  _1101 = _1101__PHI_TEMPORARY;
  _1102 = ((double)(int64_t)_1097);
  _1103 = _1101 / _1102;
  if ((llvm_fcmp_olt(_1103, 0))) {
    goto _1113;
  } else {
    goto _1114;
  }

_1113:
  *(uint32_t*)llvm_cbe__27_ipl = 4;
  *(uint32_t*)_1091 = 4;
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1097;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1102;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1103;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
  _1109__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

_1114:
  _1104 =  /*tail*/ log(_1103);
  _1105 = *(uint32_t*)_1091;
  if ((_1105 == 0u)) {
    goto _1115;
  } else {
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1097;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1102;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1103;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
    _1109__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  }

_1115:
  if ((llvm_fcmp_uno(_1104, 0))) {
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1097;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1102;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1103;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
    _1109__PHI_TEMPORARY = _1104;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;
  } else {
    goto _1116;
  }

_1116:
  _1107 = llvm_select_f64(((llvm_fcmp_une(_1104, 0)) | (((int64_t)((_1106__BITCAST_TEMPORARY.Double = _1104, _1106__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))), 0, _1104);
  _1108 = llvm_select_f64((llvm_fcmp_ogt(_1104, _1107)), _1104, _1107);
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1097;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1102;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1103;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1096;   /* for PHI node */
  _1109__PHI_TEMPORARY = _1108;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit;

llvm_cbe_augmented__ZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE2_clEvENKUlvE0_clEv_2e_exit:
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_22_2e_0 = llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  _1109 = _1109__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_8(llvm_ctor_unnamed_9(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, llvm_ctor_unnamed_21(0, 0, 0, 0), ((void*)/*NULL*/0), 0, 0), 0);
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__27_ipl;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = _1090;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__27_mi;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = _1089;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert.field0.field5.field0 = 1;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert.field0.field5.field1 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_2_2e_insert.field0.field5.field2 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_3_2e_insert.field0.field5.field3 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = _1091;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = (_1092 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_22_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_insert.field1 = _1109;
  return llvm_cbe__2e_fca_2e_1_2e_insert;
}


static struct l_unnamed_10 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE5_clEv(void* _1117, void* llvm_cbe__27_) {
  void* llvm_cbe__27_ipl;
  void* _1118;
  uint32_t _1119;
  void* _1120;
  uint64_t _1121;
  void* llvm_cbe__27_ipl7;
  void* _1122;
  uint64_t _1123;
  void* _1124;
  double _1125;
  void* llvm_cbe__27_ipl8;
  void* _1126;
  void* _1127;
  double _1128;
  double _1129;
  double _1130;
  double _1131;
  uint32_t _1132;
  void* llvm_cbe_calloc;
  void* _1133;
  void* llvm_cbe__27_mi14;
  void* _1134;
  void* llvm_cbe__27_ipg11;
  void* _1135;
  void* llvm_cbe__27_ipl13;
  void* _1136;
  double llvm_cbe__2e_sroa_2e_18_2e_0;
  double llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_16_2e_0;
  double llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_14_2e_0;
  void* llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_0;
  void* llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0;
  void* llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_0;
  void* llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_0;
  void* llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  void* _1137;
  void* _1137__PHI_TEMPORARY;
  void* _1138;
  void* _1138__PHI_TEMPORARY;
  uint64_t _1139;
  uint64_t _1139__PHI_TEMPORARY;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  struct l_unnamed_10 llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;

  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _1118 = *(void**)_1117;
  _1119 = *(uint32_t*)_1118;
  if ((_1119 == 0u)) {
    goto _1140;
  } else {
    _1137__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1138__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1139__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _1141;
  }

_1140:
  _1120 = *(void**)(((&((uint8_t*)_1117)[((int64_t)8)])));
  _1121 = *(uint64_t*)(((&((uint8_t*)_1120)[((int64_t)8)])));
  if ((((int64_t)_1121) < ((int64_t)UINT64_C(2)))) {
    goto _1142;
  } else {
    goto _1143;
  }

_1142:
  *(uint32_t*)llvm_cbe__27_ipl = 3;
  *(uint32_t*)_1118 = 3;
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  _1137__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1138__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1139__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _1141;

_1143:
  llvm_cbe__27_ipl7 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)8)])));
  _1122 = *(void**)(((&((uint8_t*)_1117)[((int64_t)24)])));
  _1123 = *(uint64_t*)_1122;
  _1124 = *(void**)(((&((uint8_t*)_1117)[((int64_t)16)])));
  _1125 = *(double*)_1124;
  llvm_cbe__27_ipl8 = *(void**)llvm_cbe__27_ipl7;
  _1126 = *(void**)_1120;
  _1127 = ((&((uint8_t*)_1126)[((int64_t)8)]));
  _1128 = *(double*)_1127;
  _1129 = ((double)(int64_t)_1123);
  _1130 = _1128 - (_1125 * _1129);
  _1131 =  /*tail*/ exp(_1130);
  _1132 = *(uint32_t*)_1118;
  if ((_1132 == 0u)) {
    goto _1144;
  } else {
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1130;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1129;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1127;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl8;   /* for PHI node */
    _1137__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1138__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1139__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _1141;
  }

_1144:
  llvm_cbe_calloc =  /*tail*/ calloc(1, 16);
  _1133 =  /*tail*/ malloc(16);
  llvm_cbe__27_mi14 =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi14) = 0;
  _1134 =  /*tail*/ malloc(8);
  *(void**)llvm_cbe_calloc = llvm_cbe__27_mi14;
  *(void**)_1133 = _1134;
  llvm_cbe__27_ipg11 = ((&((uint8_t*)llvm_cbe__27_ipl)[((int64_t)8)]));
  _1135 = ((&((uint8_t*)_1118)[((int64_t)8)]));
  llvm_cbe__27_ipl13 = *(void**)llvm_cbe__27_ipg11;
  _1136 = *(void**)_1135;
  *(void**)(((&((uint8_t*)llvm_cbe_calloc)[((int64_t)8)]))) = llvm_cbe__27_ipl13;
  *(void**)(((&((uint8_t*)_1133)[((int64_t)8)]))) = _1136;
  *(void**)llvm_cbe__27_ipg11 = llvm_cbe_calloc;
  *(void**)_1135 = _1133;
  *(double*)_1134 = _1131;
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1130;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1129;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1127;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1133;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = _1134;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi14;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl8;   /* for PHI node */
  _1137__PHI_TEMPORARY = llvm_cbe__27_mi14;   /* for PHI node */
  _1138__PHI_TEMPORARY = _1134;   /* for PHI node */
  _1139__PHI_TEMPORARY = 1;   /* for PHI node */
  goto _1141;

_1141:
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_0 = llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0 = llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_0 = llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  _1137 = _1137__PHI_TEMPORARY;
  _1138 = _1138__PHI_TEMPORARY;
  _1139 = _1139__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_10(llvm_ctor_unnamed_11(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, 0, ((void*)/*NULL*/0), 0, 0, 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0));
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__2e_sroa_2e_0_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = llvm_cbe__2e_sroa_2e_2_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert.field0.field5 = (_1119 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert.field0.field10 = llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert.field1.field0 = _1138;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert = llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert.field1.field1 = _1139;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert = llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert.field2.field0 = _1137;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert = llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert.field2.field1 = _1139;
  return llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;
}


static struct l_unnamed_12 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE6_clEv(void* _1145, void* llvm_cbe__27_) {
  void* llvm_cbe__27_ipl;
  void* _1146;
  uint32_t _1147;
  void* _1148;
  uint64_t _1149;
  uint64_t _1150;
  uint64_t _1151;
  uint64_t _1152;
  uint64_t _1153;
  uint64_t _1153__PHI_TEMPORARY;
  void* llvm_cbe__27_ipl13;
  void* _1154;
  uint64_t _1155;
  uint64_t _1156;
  void* llvm_cbe_calloc;
  void* _1157;
  uint64_t _1158;
  void* llvm_cbe__27_mi17;
  void* _1159;
  void* llvm_cbe__27_ipg14;
  void* _1160;
  void* llvm_cbe__27_ipl16;
  void* _1161;
  void* llvm_cbe__2e_sroa_2e_6_2e_2;
  void* llvm_cbe__2e_sroa_2e_6_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_2;
  void* llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_2;
  void* llvm_cbe__2e_sroa_2e_2_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_2;
  void* llvm_cbe__2e_sroa_2e_0_2e_2__PHI_TEMPORARY;
  void* _1162;
  void* _1162__PHI_TEMPORARY;
  void* _1163;
  void* _1163__PHI_TEMPORARY;
  void* _1164;
  void* llvm_cbe__27_ipl18;
  void* _1165;
  void* _1166;
  uint64_t llvm_cbe_umin;
  uint64_t llvm_cbe_n_2e_vec;
  uint64_t llvm_cbe_index;
  uint64_t llvm_cbe_index__PHI_TEMPORARY;
  struct l_vector_2_double llvm_cbe_wide_2e_load;
  uint64_t llvm_cbe_index_2e_next;
  uint64_t llvm_cbe_iv_2e_ph;
  uint64_t llvm_cbe_iv_2e_ph__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  double _1167;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_2;
  void* llvm_cbe__2e_sroa_2e_20_2e_2__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_2;
  void* llvm_cbe__2e_sroa_2e_8_2e_2__PHI_TEMPORARY;
  void* _1168;
  void* _1169;
  void* _1170;
  void* llvm_cbe__27_ipl20;
  void* _1171;
  void* _1172;
  uint64_t _1173;
  uint64_t _1174;
  uint64_t _1175;
  llvm_cbe_bool _1176;
  llvm_cbe_bool _1177;
  void* llvm_cbe__27_ipl28_cache_2e_0;
  void* llvm_cbe__27_ipl28_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache_2e_0;
  void* llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache30_2e_0;
  void* llvm_cbe__cache30_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache32_2e_0;
  void* llvm_cbe__cache32_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache34_2e_0;
  void* llvm_cbe__cache34_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache37_2e_0;
  void* llvm_cbe__cache37_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache40_2e_0;
  void* llvm_cbe__cache40_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache43_2e_0;
  void* llvm_cbe__cache43_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache45_2e_0;
  void* llvm_cbe__cache45_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache47_2e_0;
  void* llvm_cbe__cache47_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache49_2e_0;
  void* llvm_cbe__cache49_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv8;
  uint64_t llvm_cbe_iv8__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next9;
  uint64_t _1178;
  uint64_t _1179;
  uint64_t _1180;
  uint64_t _1181;
  void* _1182;
  uint64_t _1183;
  void* _1184;
  void* _1185;
  void* _1186;
  void* _1187;
  void* _1188;
  void* _1189;
  void* _1190;
  void* _1191;
  void* _1192;
  void* _1193;
  void* _1194;
  void* _1194__PHI_TEMPORARY;
  void* _1195;
  void* _1195__PHI_TEMPORARY;
  void* _1196;
  void* _1196__PHI_TEMPORARY;
  void* _1197;
  void* _1197__PHI_TEMPORARY;
  void* _1198;
  void* _1198__PHI_TEMPORARY;
  void* _1199;
  void* _1199__PHI_TEMPORARY;
  void* _1200;
  void* _1200__PHI_TEMPORARY;
  void* _1201;
  void* _1201__PHI_TEMPORARY;
  void* _1202;
  void* _1202__PHI_TEMPORARY;
  void* _1203;
  void* _1203__PHI_TEMPORARY;
  void* _1204;
  void* _1204__PHI_TEMPORARY;
  uint64_t _1205;
  uint64_t _1206;
  uint64_t _1207;
  double _1208;
  uint64_t _1209;
  uint64_t _1210;
  void* _1211;
  void* _1212;
  void* _1213;
  void* _1214;
  uint64_t llvm_cbe_iv10;
  uint64_t llvm_cbe_iv10__PHI_TEMPORARY;
  double _1215;
  double _1215__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next11;
  uint64_t _1216;
  void* _1217;
  void* _1218;
  uint64_t _1219;
  uint64_t _1220;
  void* _1221;
  void* _1222;
  void* _1223;
  void* _1224;
  void* _1225;
  void* _1226;
  void* _1227;
  void* _1228;
  void* _1228__PHI_TEMPORARY;
  uint64_t _1229;
  uint64_t _1230;
  double _1231;
  void* llvm_cbe__27_ipl28;
  void* _1232;
  void* _1233;
  void* _1234;
  void* _1235;
  double _1236;
  void* _1237;
  double _1238;
  double _1239;
  double _1240;
  double _1241;
  uint32_t _1242;
  double _1243;
  double _1244;
  double _1244__PHI_TEMPORARY;
  double _1245;
  double _1246;
  double _1246__PHI_TEMPORARY;
  uint64_t _1247;
  void* llvm_cbe__2e_sroa_2e_40_2e_1;
  void* llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_38_2e_1;
  void* llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_36_2e_1;
  void* llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_34_2e_1;
  void* llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_1;
  void* llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_30_2e_1;
  void* llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_28_2e_1;
  void* llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_26_2e_1;
  void* llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_1;
  void* llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_1;
  void* llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_1;
  void* llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_1;
  void* llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_1;
  void* llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_1;
  void* llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_1;
  void* llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_1;
  void* llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_1;
  void* llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY;
  uint32_t _1248;
  uint32_t _1248__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_0;
  void* llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_38_2e_0;
  void* llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_36_2e_0;
  void* llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_34_2e_0;
  void* llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_32_2e_0;
  void* llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_30_2e_0;
  void* llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_28_2e_0;
  void* llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_26_2e_0;
  void* llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_0;
  void* llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_0;
  void* llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_14_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_42_2e_0;
  void* llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_0;
  void* llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_0;
  void* llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0;
  void* llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_0;
  void* llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_0;
  void* llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  void* _1249;
  void* _1249__PHI_TEMPORARY;
  void* _1250;
  void* _1250__PHI_TEMPORARY;
  uint64_t _1251;
  uint64_t _1251__PHI_TEMPORARY;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_20_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_0_2e_21_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  struct l_unnamed_12 llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;

  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _1146 = *(void**)_1145;
  _1147 = *(uint32_t*)_1146;
  if ((_1147 == 0u)) {
    goto _1252;
  } else {
    _1249__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1250__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1251__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit3;
  }

_1252:
  _1148 = *(void**)(((&((uint8_t*)_1145)[((int64_t)8)])));
  _1149 = *(uint64_t*)(((&((uint8_t*)_1148)[((int64_t)8)])));
  _1150 = *(uint64_t*)_1148;
  if ((((int64_t)_1149) < ((int64_t)_1150))) {
    _1153__PHI_TEMPORARY = 0;   /* for PHI node */
    goto _1253;
  } else {
    goto _1254;
  }

_1254:
  _1151 = llvm_sub_u64(_1149, _1150);
  if ((((uint64_t)_1151) > ((uint64_t)UINT64_C(9223372036854775806)))) {
    _1248__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1255;
  }

_1255:
  _1152 = llvm_add_u64(_1151, 1);
  _1153__PHI_TEMPORARY = _1152;   /* for PHI node */
  goto _1253;

_1253:
  _1153 = _1153__PHI_TEMPORARY;
  llvm_cbe__27_ipl13 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)24)])));
  _1154 = *(void**)(((&((uint8_t*)_1145)[((int64_t)24)])));
  _1155 = *(uint64_t*)(((&((uint8_t*)_1154)[((int64_t)8)])));
  _1156 = llvm_add_u64(_1155, _1153);
  if ((((uint64_t)_1156) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    _1248__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1256;
  }

_1256:
  if ((_1156 == UINT64_C(0))) {
    _1162__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1163__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    goto _1257;
  } else {
    goto _1258;
  }

_1258:
  llvm_cbe_calloc =  /*tail*/ calloc(1, 16);
  _1157 =  /*tail*/ malloc(16);
  _1158 = _1156 << 3;
  llvm_cbe__27_mi17 =  /*tail*/ calloc(1, _1158);
  _1159 =  /*tail*/ calloc(1, _1158);
  *(void**)llvm_cbe_calloc = llvm_cbe__27_mi17;
  *(void**)_1157 = _1159;
  llvm_cbe__27_ipg14 = ((&((uint8_t*)llvm_cbe__27_ipl)[((int64_t)8)]));
  _1160 = ((&((uint8_t*)_1146)[((int64_t)8)]));
  llvm_cbe__27_ipl16 = *(void**)llvm_cbe__27_ipg14;
  _1161 = *(void**)_1160;
  *(void**)(((&((uint8_t*)llvm_cbe_calloc)[((int64_t)8)]))) = llvm_cbe__27_ipl16;
  *(void**)(((&((uint8_t*)_1157)[((int64_t)8)]))) = _1161;
  *(void**)llvm_cbe__27_ipg14 = llvm_cbe_calloc;
  *(void**)_1160 = _1157;
  llvm_cbe__2e_sroa_2e_6_2e_2__PHI_TEMPORARY = _1157;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_2__PHI_TEMPORARY = _1159;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_2__PHI_TEMPORARY = llvm_cbe__27_mi17;   /* for PHI node */
  _1162__PHI_TEMPORARY = llvm_cbe__27_mi17;   /* for PHI node */
  _1163__PHI_TEMPORARY = _1159;   /* for PHI node */
  goto _1257;

_1257:
  llvm_cbe__2e_sroa_2e_6_2e_2 = llvm_cbe__2e_sroa_2e_6_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_2 = llvm_cbe__2e_sroa_2e_4_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_2 = llvm_cbe__2e_sroa_2e_2_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_2 = llvm_cbe__2e_sroa_2e_0_2e_2__PHI_TEMPORARY;
  _1162 = _1162__PHI_TEMPORARY;
  _1163 = _1163__PHI_TEMPORARY;
  _1164 = ((&((uint8_t*)_1163)[((int64_t)-8)]));
  if ((((int64_t)_1155) < ((int64_t)UINT64_C(1)))) {
    goto llvm_cbe__2e_loopexit7;
  } else {
    goto _1259;
  }

_1259:
  llvm_cbe__27_ipl18 = *(void**)llvm_cbe__27_ipl13;
  _1165 = *(void**)_1154;
  _1166 = ((&((uint8_t*)_1165)[((int64_t)-8)]));
  llvm_cbe_umin =  /*tail*/ llvm_OC_umin_OC_i64(_1156, (llvm_add_u64(_1155, -1)));
  if ((llvm_select_llvm_cbe_bool((((uint64_t)llvm_cbe_umin) < ((uint64_t)UINT64_C(4))), 1, (((uint64_t)(llvm_sub_u64((((uint64_t)(uintptr_t)_1163)), (((uint64_t)(uintptr_t)_1165))))) < ((uint64_t)UINT64_C(32)))))) {
    llvm_cbe_iv_2e_ph__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph_2e_preheader;
  } else {
    goto llvm_cbe_vector_2e_ph;
  }

llvm_cbe_vector_2e_ph:
  llvm_cbe_n_2e_vec = llvm_cbe_umin & INT64_C(2305843009213693950);
  llvm_cbe_index__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_vector_2e_body;

  do {     /* Syntactic loop 'vector.body' to make GCC happy */
llvm_cbe_vector_2e_body:
  llvm_cbe_index = llvm_cbe_index__PHI_TEMPORARY;
  llvm_cbe_wide_2e_load = __UNALIGNED_LOAD__(struct l_vector_2_double, 8, (((&((double*)_1165)[((int64_t)llvm_cbe_index)]))));
  __UNALIGNED_LOAD__(struct l_vector_2_double, 8, (((&((double*)_1163)[((int64_t)llvm_cbe_index)])))) = llvm_cbe_wide_2e_load;
  llvm_cbe_index_2e_next = llvm_add_u64(llvm_cbe_index, 2);
  if ((llvm_cbe_index_2e_next == llvm_cbe_n_2e_vec)) {
    llvm_cbe_iv_2e_ph__PHI_TEMPORARY = llvm_cbe_n_2e_vec;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph_2e_preheader;
  } else {
    llvm_cbe_index__PHI_TEMPORARY = llvm_cbe_index_2e_next;   /* for PHI node */
    goto llvm_cbe_vector_2e_body;
  }

  } while (1); /* end of syntactic loop 'vector.body' */
llvm_cbe_scalar_2e_ph_2e_preheader:
  llvm_cbe_iv_2e_ph = llvm_cbe_iv_2e_ph__PHI_TEMPORARY;
  llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_ph;   /* for PHI node */
  goto llvm_cbe_scalar_2e_ph;

  do {     /* Syntactic loop 'scalar.ph' to make GCC happy */
llvm_cbe_scalar_2e_ph:
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  if ((llvm_cbe_iv == _1156)) {
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = _1166;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__27_ipl18;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1260;
  }

_1260:
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _1167 = *(double*)(((&((double*)_1165)[((int64_t)llvm_cbe_iv)])));
  *(double*)(((&((double*)_1163)[((int64_t)llvm_cbe_iv)]))) = _1167;
  if ((llvm_cbe_iv_2e_next == _1155)) {
    llvm_cbe__2e_sroa_2e_20_2e_2__PHI_TEMPORARY = _1166;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_2__PHI_TEMPORARY = llvm_cbe__27_ipl18;   /* for PHI node */
    goto llvm_cbe__2e_loopexit7;
  } else {
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    goto llvm_cbe_scalar_2e_ph;
  }

  } while (1); /* end of syntactic loop 'scalar.ph' */
llvm_cbe__2e_loopexit7:
  llvm_cbe__2e_sroa_2e_20_2e_2 = llvm_cbe__2e_sroa_2e_20_2e_2__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_2 = llvm_cbe__2e_sroa_2e_8_2e_2__PHI_TEMPORARY;
  if ((((int64_t)_1153) < ((int64_t)UINT64_C(1)))) {
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1150;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1149;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1249__PHI_TEMPORARY = _1162;   /* for PHI node */
    _1250__PHI_TEMPORARY = _1163;   /* for PHI node */
    _1251__PHI_TEMPORARY = _1156;   /* for PHI node */
    goto llvm_cbe__2e_loopexit3;
  } else {
    goto _1261;
  }

_1261:
  _1168 = *(void**)(((&((uint8_t*)_1145)[((int64_t)32)])));
  _1169 = *(void**)(((&((uint8_t*)_1145)[((int64_t)40)])));
  _1170 = *(void**)(((&((uint8_t*)_1145)[((int64_t)48)])));
  llvm_cbe__27_ipl20 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)56)])));
  _1171 = *(void**)(((&((uint8_t*)_1145)[((int64_t)56)])));
  _1172 = ((&((uint8_t*)_1171)[((int64_t)8)]));
  _1173 = *(uint64_t*)_1148;
  _1174 = llvm_sub_u64(_1149, _1173);
  _1175 = llvm_add_u64(_1173, -2);
  _1176 = (((int64_t)_1149) < ((int64_t)_1173)) | (((uint64_t)_1174) < ((uint64_t)UINT64_C(9223372036854775807)));
  _1177 = (((int64_t)_1149) < ((int64_t)_1173)) | (((uint64_t)_1174) > ((uint64_t)UINT64_C(9223372036854775806)));
  llvm_cbe__27_ipl28_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache30_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache32_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache34_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache37_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache40_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache43_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache45_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache47_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache49_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv8__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _1262;

  do {     /* Syntactic loop '' to make GCC happy */
_1262:
  llvm_cbe__27_ipl28_cache_2e_0 = llvm_cbe__27_ipl28_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache_2e_0 = llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache30_2e_0 = llvm_cbe__cache30_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache32_2e_0 = llvm_cbe__cache32_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache34_2e_0 = llvm_cbe__cache34_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache37_2e_0 = llvm_cbe__cache37_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache40_2e_0 = llvm_cbe__cache40_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache43_2e_0 = llvm_cbe__cache43_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache45_2e_0 = llvm_cbe__cache45_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache47_2e_0 = llvm_cbe__cache47_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache49_2e_0 = llvm_cbe__cache49_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv8 = llvm_cbe_iv8__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next9 = llvm_add_u64(llvm_cbe_iv8, 1);
  _1178 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next9);
  if ((((llvm_cbe_iv8 & 1) == UINT64_C(0)) & (((uint64_t)_1178) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i19;
  } else {
    _1194__PHI_TEMPORARY = llvm_cbe__cache_2e_0;   /* for PHI node */
    _1195__PHI_TEMPORARY = llvm_cbe__cache32_2e_0;   /* for PHI node */
    _1196__PHI_TEMPORARY = llvm_cbe__cache37_2e_0;   /* for PHI node */
    _1197__PHI_TEMPORARY = llvm_cbe__cache43_2e_0;   /* for PHI node */
    _1198__PHI_TEMPORARY = llvm_cbe__cache47_2e_0;   /* for PHI node */
    _1199__PHI_TEMPORARY = llvm_cbe__cache49_2e_0;   /* for PHI node */
    _1200__PHI_TEMPORARY = llvm_cbe__cache45_2e_0;   /* for PHI node */
    _1201__PHI_TEMPORARY = llvm_cbe__cache40_2e_0;   /* for PHI node */
    _1202__PHI_TEMPORARY = llvm_cbe__cache34_2e_0;   /* for PHI node */
    _1203__PHI_TEMPORARY = llvm_cbe__cache30_2e_0;   /* for PHI node */
    _1204__PHI_TEMPORARY = llvm_cbe__27_ipl28_cache_2e_0;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit20;
  }

llvm_cbe_grow_2e_i19:
  _1179 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next9, 1);
  _1180 = llvm_sub_u64(64, _1179);
  _1181 = 8 << _1180;
  _1182 =  /*tail*/ realloc(llvm_cbe__cache49_2e_0, _1181);
  _1183 = 1 << _1180;
  _1184 =  /*tail*/ realloc(llvm_cbe__cache47_2e_0, _1183);
  _1185 =  /*tail*/ realloc(llvm_cbe__cache45_2e_0, _1181);
  _1186 =  /*tail*/ realloc(llvm_cbe__cache43_2e_0, _1181);
  _1187 =  /*tail*/ realloc(llvm_cbe__cache40_2e_0, _1181);
  _1188 =  /*tail*/ realloc(llvm_cbe__cache37_2e_0, _1181);
  _1189 =  /*tail*/ realloc(llvm_cbe__cache34_2e_0, _1181);
  _1190 =  /*tail*/ realloc(llvm_cbe__cache32_2e_0, _1181);
  _1191 =  /*tail*/ realloc(llvm_cbe__cache30_2e_0, _1181);
  _1192 =  /*tail*/ realloc(llvm_cbe__cache_2e_0, _1183);
  _1193 =  /*tail*/ realloc(llvm_cbe__27_ipl28_cache_2e_0, _1181);
  _1194__PHI_TEMPORARY = _1192;   /* for PHI node */
  _1195__PHI_TEMPORARY = _1190;   /* for PHI node */
  _1196__PHI_TEMPORARY = _1188;   /* for PHI node */
  _1197__PHI_TEMPORARY = _1186;   /* for PHI node */
  _1198__PHI_TEMPORARY = _1184;   /* for PHI node */
  _1199__PHI_TEMPORARY = _1182;   /* for PHI node */
  _1200__PHI_TEMPORARY = _1185;   /* for PHI node */
  _1201__PHI_TEMPORARY = _1187;   /* for PHI node */
  _1202__PHI_TEMPORARY = _1189;   /* for PHI node */
  _1203__PHI_TEMPORARY = _1191;   /* for PHI node */
  _1204__PHI_TEMPORARY = _1193;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit20;

llvm_cbe___enzyme_exponentialallocation_2e_exit20:
  _1194 = _1194__PHI_TEMPORARY;
  _1195 = _1195__PHI_TEMPORARY;
  _1196 = _1196__PHI_TEMPORARY;
  _1197 = _1197__PHI_TEMPORARY;
  _1198 = _1198__PHI_TEMPORARY;
  _1199 = _1199__PHI_TEMPORARY;
  _1200 = _1200__PHI_TEMPORARY;
  _1201 = _1201__PHI_TEMPORARY;
  _1202 = _1202__PHI_TEMPORARY;
  _1203 = _1203__PHI_TEMPORARY;
  _1204 = _1204__PHI_TEMPORARY;
  if (_1176) {
    goto _1263;
  } else {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_1263:
  if (((((int64_t)_1149) < ((int64_t)_1173)) | (((int64_t)_1174) < ((int64_t)llvm_cbe_iv8)))) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1264;
  }

_1264:
  _1205 = llvm_add_u64(llvm_cbe_iv8, _1173);
  _1206 = *(uint64_t*)_1168;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1194)[((int64_t)llvm_cbe_iv8)]))) = (((int64_t)_1205) > ((int64_t)_1206));
  if ((((int64_t)_1205) > ((int64_t)_1206))) {
    goto _1265;
  } else {
    goto _1266;
  }

_1266:
  if (_1177) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1267;
  }

_1267:
  _1207 = llvm_add_u64(_1175, llvm_cbe_iv_2e_next9);
  if (((((int64_t)_1207) < ((int64_t)UINT64_C(1))) | (((int64_t)_1207) > ((int64_t)_1156)))) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1268;
  }

_1268:
  _1239 = *(double*)_1169;
  *(double*)(((&((double*)_1197)[((int64_t)llvm_cbe_iv8)]))) = _1239;
  _1240 = *(double*)(((&((double*)_1164)[((int64_t)_1207)])));
  *(double*)(((&((double*)_1200)[((int64_t)llvm_cbe_iv8)]))) = _1240;
  _1241 =  /*tail*/ exp(_1239);
  _1242 = *(uint32_t*)_1146;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1198)[((int64_t)llvm_cbe_iv8)]))) = (_1242 == 0u);
  if ((_1242 == 0u)) {
    goto _1269;
  } else {
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1150;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1149;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1249__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1250__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1251__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit3;
  }

_1269:
  _1243 = _1240 * _1241;
  _1246__PHI_TEMPORARY = _1243;   /* for PHI node */
  goto _1270;

_1265:
  if (_1177) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 8;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1271;
  }

_1271:
  _1208 = *(double*)_1170;
  *(double*)(((&((double*)_1203)[((int64_t)llvm_cbe_iv8)]))) = _1208;
  _1209 = *(uint64_t*)_1172;
  *(uint64_t*)(((&((uint64_t*)_1195)[((int64_t)llvm_cbe_iv8)]))) = _1209;
  _1210 =  /*tail*/ llvm_OC_smin_OC_i64((llvm_add_u64(_1205, -1)), (llvm_add_u64(_1209, -1)));
  if ((((int64_t)_1210) > ((int64_t)UINT64_C(0)))) {
    goto llvm_cbe__2e_preheader;
  } else {
    _1244__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

llvm_cbe__2e_preheader:
  _1211 = ((&((void**)_1204)[((int64_t)llvm_cbe_iv8)]));
  *(void**)_1211 = ((void*)/*NULL*/0);
  _1212 = ((&((void**)_1202)[((int64_t)llvm_cbe_iv8)]));
  *(void**)_1212 = ((void*)/*NULL*/0);
  _1213 = ((&((void**)_1196)[((int64_t)llvm_cbe_iv8)]));
  *(void**)_1213 = ((void*)/*NULL*/0);
  _1214 = ((&((void**)_1201)[((int64_t)llvm_cbe_iv8)]));
  *(void**)_1214 = ((void*)/*NULL*/0);
  llvm_cbe_iv10__PHI_TEMPORARY = 0;   /* for PHI node */
  _1215__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _1272;

  do {     /* Syntactic loop '' to make GCC happy */
_1272:
  llvm_cbe_iv10 = llvm_cbe_iv10__PHI_TEMPORARY;
  _1215 = _1215__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next11 = llvm_add_u64(llvm_cbe_iv10, 1);
  _1216 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next11);
  if ((((llvm_cbe_iv10 & 1) == UINT64_C(0)) & (((uint64_t)_1216) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i27;
  } else {
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit26;
  }

llvm_cbe___enzyme_exponentialallocation_2e_exit26:
  _1217 = *(void**)_1211;
  _1228__PHI_TEMPORARY = _1217;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit28;

llvm_cbe_grow_2e_i27:
  _1218 = *(void**)_1214;
  _1219 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next11, 1);
  _1220 = 8 << (llvm_sub_u64(64, _1219));
  _1221 =  /*tail*/ realloc(_1218, _1220);
  *(void**)_1214 = _1221;
  _1222 = *(void**)_1213;
  _1223 =  /*tail*/ realloc(_1222, _1220);
  *(void**)_1213 = _1223;
  _1224 = *(void**)_1212;
  _1225 =  /*tail*/ realloc(_1224, _1220);
  *(void**)_1212 = _1225;
  _1226 = *(void**)_1211;
  _1227 =  /*tail*/ realloc(_1226, _1220);
  _1228__PHI_TEMPORARY = _1227;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit28;

llvm_cbe___enzyme_exponentialallocation_2e_exit28:
  _1228 = _1228__PHI_TEMPORARY;
  *(void**)_1211 = _1228;
  _1229 = llvm_sub_u64(_1205, llvm_cbe_iv_2e_next11);
  if (((((int64_t)_1229) < ((int64_t)UINT64_C(1))) | (((int64_t)_1229) > ((int64_t)_1156)))) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1273;
  }

_1273:
  _1230 = llvm_sub_u64(_1209, llvm_cbe_iv_2e_next11);
  if (((((int64_t)_1230) < ((int64_t)UINT64_C(1))) | (((int64_t)_1230) > ((int64_t)_1209)))) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1274;
  }

_1274:
  _1231 = *(double*)(((&((double*)_1164)[((int64_t)_1229)])));
  llvm_cbe__27_ipl28 = *(void**)llvm_cbe__27_ipl20;
  *(void**)(((&((void**)_1228)[((int64_t)llvm_cbe_iv10)]))) = llvm_cbe__27_ipl28;
  _1232 = *(void**)_1212;
  *(double*)(((&((double*)_1232)[((int64_t)llvm_cbe_iv10)]))) = _1231;
  _1233 = *(void**)_1171;
  _1234 = ((&((uint8_t*)(((&((double*)_1233)[((int64_t)_1230)]))))[((int64_t)-8)]));
  _1235 = *(void**)_1213;
  *(void**)(((&((void**)_1235)[((int64_t)llvm_cbe_iv10)]))) = _1234;
  _1236 = *(double*)_1234;
  _1237 = *(void**)_1214;
  *(double*)(((&((double*)_1237)[((int64_t)llvm_cbe_iv10)]))) = _1236;
  _1238 = _1215 + (_1231 * _1236);
  if ((llvm_cbe_iv_2e_next11 == _1210)) {
    _1244__PHI_TEMPORARY = _1238;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  } else {
    llvm_cbe_iv10__PHI_TEMPORARY = llvm_cbe_iv_2e_next11;   /* for PHI node */
    _1215__PHI_TEMPORARY = _1238;   /* for PHI node */
    goto _1272;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit1:
  _1244 = _1244__PHI_TEMPORARY;
  *(double*)(((&((double*)_1199)[((int64_t)llvm_cbe_iv8)]))) = _1244;
  _1245 = _1208 * _1244;
  _1246__PHI_TEMPORARY = _1245;   /* for PHI node */
  goto _1270;

_1270:
  _1246 = _1246__PHI_TEMPORARY;
  _1247 = llvm_add_u64(llvm_cbe_iv_2e_next9, _1155);
  if (((((int64_t)llvm_cbe_iv8) >= ((int64_t)_1153)) | (((int64_t)_1247) < ((int64_t)UINT64_C(1))))) {
    llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1248__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1275;
  }

_1275:
  *(double*)(((&((double*)_1164)[((int64_t)_1247)]))) = _1246;
  if ((llvm_cbe_iv_2e_next9 == _1153)) {
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1173;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1155;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1150;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1149;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_2;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_2;   /* for PHI node */
    _1249__PHI_TEMPORARY = _1162;   /* for PHI node */
    _1250__PHI_TEMPORARY = _1163;   /* for PHI node */
    _1251__PHI_TEMPORARY = _1156;   /* for PHI node */
    goto llvm_cbe__2e_loopexit3;
  } else {
    llvm_cbe__27_ipl28_cache_2e_0__PHI_TEMPORARY = _1204;   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = _1194;   /* for PHI node */
    llvm_cbe__cache30_2e_0__PHI_TEMPORARY = _1203;   /* for PHI node */
    llvm_cbe__cache32_2e_0__PHI_TEMPORARY = _1195;   /* for PHI node */
    llvm_cbe__cache34_2e_0__PHI_TEMPORARY = _1202;   /* for PHI node */
    llvm_cbe__cache37_2e_0__PHI_TEMPORARY = _1196;   /* for PHI node */
    llvm_cbe__cache40_2e_0__PHI_TEMPORARY = _1201;   /* for PHI node */
    llvm_cbe__cache43_2e_0__PHI_TEMPORARY = _1197;   /* for PHI node */
    llvm_cbe__cache45_2e_0__PHI_TEMPORARY = _1200;   /* for PHI node */
    llvm_cbe__cache47_2e_0__PHI_TEMPORARY = _1198;   /* for PHI node */
    llvm_cbe__cache49_2e_0__PHI_TEMPORARY = _1199;   /* for PHI node */
    llvm_cbe_iv8__PHI_TEMPORARY = llvm_cbe_iv_2e_next9;   /* for PHI node */
    goto _1262;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit:
  llvm_cbe__2e_sroa_2e_40_2e_1 = llvm_cbe__2e_sroa_2e_40_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_38_2e_1 = llvm_cbe__2e_sroa_2e_38_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_36_2e_1 = llvm_cbe__2e_sroa_2e_36_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_1 = llvm_cbe__2e_sroa_2e_34_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_1 = llvm_cbe__2e_sroa_2e_32_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_1 = llvm_cbe__2e_sroa_2e_30_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_28_2e_1 = llvm_cbe__2e_sroa_2e_28_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_26_2e_1 = llvm_cbe__2e_sroa_2e_26_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_1 = llvm_cbe__2e_sroa_2e_24_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_22_2e_1 = llvm_cbe__2e_sroa_2e_22_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_1 = llvm_cbe__2e_sroa_2e_20_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_1 = llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_1 = llvm_cbe__2e_sroa_2e_42_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_1 = llvm_cbe__2e_sroa_2e_10_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_1 = llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_1 = llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_1 = llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_1 = llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_1 = llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY;
  _1248 = _1248__PHI_TEMPORARY;
  *(uint32_t*)llvm_cbe__27_ipl = _1248;
  *(uint32_t*)_1146 = _1248;
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_40_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_38_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_36_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_34_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_32_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_30_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_28_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_26_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_24_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_22_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_20_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_18_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1150;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1149;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_42_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_10_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_1;   /* for PHI node */
  _1249__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1250__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1251__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit3;

llvm_cbe__2e_loopexit3:
  llvm_cbe__2e_sroa_2e_40_2e_0 = llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_38_2e_0 = llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_36_2e_0 = llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_0 = llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_0 = llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_0 = llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_28_2e_0 = llvm_cbe__2e_sroa_2e_28_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_26_2e_0 = llvm_cbe__2e_sroa_2e_26_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_0 = llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_22_2e_0 = llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_0 = llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_42_2e_0 = llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_0 = llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0 = llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_0 = llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  _1249 = _1249__PHI_TEMPORARY;
  _1250 = _1250__PHI_TEMPORARY;
  _1251 = _1251__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_12(llvm_ctor_unnamed_13(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, 0, 0, 0, ((void*)/*NULL*/0), 0, ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0)), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0));
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__2e_sroa_2e_0_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = llvm_cbe__2e_sroa_2e_2_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert.field0.field5 = llvm_cbe__2e_sroa_2e_10_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = (_1147 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert.field0.field10 = llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert = llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert.field0.field11 = llvm_cbe__2e_sroa_2e_22_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert = llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert.field0.field12 = llvm_cbe__2e_sroa_2e_24_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert = llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert.field0.field13 = llvm_cbe__2e_sroa_2e_26_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert = llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert.field0.field14 = llvm_cbe__2e_sroa_2e_28_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert = llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert.field0.field15 = llvm_cbe__2e_sroa_2e_30_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert = llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert.field0.field16 = llvm_cbe__2e_sroa_2e_32_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert = llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert.field0.field17 = llvm_cbe__2e_sroa_2e_34_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert = llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert.field0.field18 = llvm_cbe__2e_sroa_2e_36_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert = llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert.field0.field19 = llvm_cbe__2e_sroa_2e_38_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_20_2e_insert = llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_20_2e_insert.field0.field20 = llvm_cbe__2e_sroa_2e_40_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_21_2e_insert = llvm_cbe__2e_fca_2e_0_2e_20_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_21_2e_insert.field0.field21 = llvm_cbe__2e_sroa_2e_42_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_21_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert.field1.field0 = _1250;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert = llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert.field1.field1 = _1251;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert = llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert.field2.field0 = _1249;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert = llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert.field2.field1 = _1251;
  return llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;
}


static struct l_unnamed_14 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE7_clEv(void* _1276, void* llvm_cbe__27_) {
  void* llvm_cbe__27_ipl;
  void* _1277;
  uint32_t _1278;
  void* _1279;
  uint64_t _1280;
  void* llvm_cbe__27_ipl7;
  void* _1281;
  void* _1282;
  uint64_t _1283;
  void* llvm_cbe_calloc;
  void* _1284;
  uint64_t _1285;
  void* llvm_cbe__27_mi11;
  void* _1286;
  void* llvm_cbe__27_ipg8;
  void* _1287;
  void* llvm_cbe__27_ipl10;
  void* _1288;
  uint64_t _1289;
  void* llvm_cbe__27_ipl13_cache_2e_0;
  void* llvm_cbe__27_ipl13_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache_2e_0;
  void* llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  uint64_t _1290;
  uint64_t _1291;
  uint64_t _1292;
  void* _1293;
  void* _1294;
  void* _1295;
  void* _1295__PHI_TEMPORARY;
  void* _1296;
  void* _1296__PHI_TEMPORARY;
  uint64_t _1297;
  void* llvm_cbe__27_ipl13;
  void* _1298;
  void* _1299;
  double _1300;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_1;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_18_2e_1;
  void* llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_1;
  void* llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_1;
  void* llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_1;
  void* llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_1;
  void* llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_1;
  void* llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY;
  uint32_t _1301;
  uint32_t _1301__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_14_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_12_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_18_2e_0;
  void* llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_6_2e_0;
  void* llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_4_2e_0;
  void* llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_2_2e_0;
  void* llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_0_2e_0;
  void* llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  void* _1302;
  void* _1302__PHI_TEMPORARY;
  void* _1303;
  void* _1303__PHI_TEMPORARY;
  uint64_t _1304;
  uint64_t _1304__PHI_TEMPORARY;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  struct l_unnamed_14 llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;

  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _1277 = *(void**)_1276;
  _1278 = *(uint32_t*)_1277;
  if ((_1278 == 0u)) {
    goto _1305;
  } else {
    _1302__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1303__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1304__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  }

_1305:
  _1279 = *(void**)(((&((uint8_t*)_1276)[((int64_t)8)])));
  _1280 = *(uint64_t*)_1279;
  llvm_cbe__27_ipl7 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)16)])));
  _1281 = *(void**)(((&((uint8_t*)_1276)[((int64_t)16)])));
  _1282 = *(void**)(((&((uint8_t*)_1276)[((int64_t)24)])));
  _1283 = *(uint64_t*)_1282;
  if ((((uint64_t)_1280) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    _1301__PHI_TEMPORARY = 2;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1306;
  }

_1306:
  if ((_1280 == UINT64_C(0))) {
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1283;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    _1302__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1303__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1304__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  } else {
    goto _1307;
  }

_1307:
  llvm_cbe_calloc =  /*tail*/ calloc(1, 16);
  _1284 =  /*tail*/ malloc(16);
  _1285 = _1280 << 3;
  llvm_cbe__27_mi11 =  /*tail*/ calloc(1, _1285);
  _1286 =  /*tail*/ calloc(1, _1285);
  *(void**)llvm_cbe_calloc = llvm_cbe__27_mi11;
  *(void**)_1284 = _1286;
  llvm_cbe__27_ipg8 = ((&((uint8_t*)llvm_cbe__27_ipl)[((int64_t)8)]));
  _1287 = ((&((uint8_t*)_1277)[((int64_t)8)]));
  llvm_cbe__27_ipl10 = *(void**)llvm_cbe__27_ipg8;
  _1288 = *(void**)_1287;
  *(void**)(((&((uint8_t*)llvm_cbe_calloc)[((int64_t)8)]))) = llvm_cbe__27_ipl10;
  *(void**)(((&((uint8_t*)_1284)[((int64_t)8)]))) = _1288;
  *(void**)llvm_cbe__27_ipg8 = llvm_cbe_calloc;
  *(void**)_1287 = _1284;
  _1289 = *(uint64_t*)(((&((uint8_t*)_1281)[((int64_t)8)])));
  llvm_cbe__27_ipl13_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
  goto _1308;

  do {     /* Syntactic loop '' to make GCC happy */
_1308:
  llvm_cbe__27_ipl13_cache_2e_0 = llvm_cbe__27_ipl13_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache_2e_0 = llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _1290 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next);
  if ((((llvm_cbe_iv & 1) == UINT64_C(0)) & (((uint64_t)_1290) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i1;
  } else {
    _1295__PHI_TEMPORARY = llvm_cbe__cache_2e_0;   /* for PHI node */
    _1296__PHI_TEMPORARY = llvm_cbe__27_ipl13_cache_2e_0;   /* for PHI node */
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;
  }

llvm_cbe_grow_2e_i1:
  _1291 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next, 1);
  _1292 = 8 << (llvm_sub_u64(64, _1291));
  _1293 =  /*tail*/ realloc(llvm_cbe__cache_2e_0, _1292);
  _1294 =  /*tail*/ realloc(llvm_cbe__27_ipl13_cache_2e_0, _1292);
  _1295__PHI_TEMPORARY = _1293;   /* for PHI node */
  _1296__PHI_TEMPORARY = _1294;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit2;

llvm_cbe___enzyme_exponentialallocation_2e_exit2:
  _1295 = _1295__PHI_TEMPORARY;
  _1296 = _1296__PHI_TEMPORARY;
  _1297 = llvm_add_u64(llvm_cbe_iv_2e_next, _1283);
  if (((((int64_t)llvm_cbe_iv) >= ((int64_t)_1280)) | (llvm_select_llvm_cbe_bool((((int64_t)_1297) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_1297) > ((int64_t)_1289)))))) {
    llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY = _1289;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY = _1295;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY = _1296;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY = _1284;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY = _1286;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY = llvm_cbe__27_mi11;   /* for PHI node */
    _1301__PHI_TEMPORARY = 3;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1309;
  }

_1309:
  llvm_cbe__27_ipl13 = *(void**)llvm_cbe__27_ipl7;
  _1298 = *(void**)_1281;
  _1299 = ((&((uint8_t*)(((&((double*)_1298)[((int64_t)_1297)]))))[((int64_t)-8)]));
  _1300 = *(double*)_1299;
  *(double*)(((&((double*)_1286)[((int64_t)llvm_cbe_iv)]))) = _1300;
  *(void**)(((&((void**)_1295)[((int64_t)llvm_cbe_iv)]))) = _1299;
  *(void**)(((&((void**)_1296)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe__27_ipl13;
  if ((llvm_cbe_iv_2e_next == _1280)) {
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = _1289;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1283;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1280;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1295;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = _1296;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = _1284;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = _1286;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi11;   /* for PHI node */
    _1302__PHI_TEMPORARY = llvm_cbe__27_mi11;   /* for PHI node */
    _1303__PHI_TEMPORARY = _1286;   /* for PHI node */
    _1304__PHI_TEMPORARY = _1280;   /* for PHI node */
    goto llvm_cbe__2e_loopexit1;
  } else {
    llvm_cbe__27_ipl13_cache_2e_0__PHI_TEMPORARY = _1296;   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = _1295;   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    goto _1308;
  }

  } while (1); /* end of syntactic loop '' */
llvm_cbe__2e_loopexit:
  llvm_cbe__2e_sroa_2e_16_2e_1 = llvm_cbe__2e_sroa_2e_16_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_1 = llvm_cbe__2e_sroa_2e_18_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_1 = llvm_cbe__2e_sroa_2e_8_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_1 = llvm_cbe__2e_sroa_2e_6_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_1 = llvm_cbe__2e_sroa_2e_4_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_1 = llvm_cbe__2e_sroa_2e_2_2e_1__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_1 = llvm_cbe__2e_sroa_2e_0_2e_1__PHI_TEMPORARY;
  _1301 = _1301__PHI_TEMPORARY;
  *(uint32_t*)llvm_cbe__27_ipl = _1301;
  *(uint32_t*)_1277 = _1301;
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_16_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1283;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = _1280;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_18_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_8_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_6_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_4_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_2_2e_1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY = llvm_cbe__2e_sroa_2e_0_2e_1;   /* for PHI node */
  _1302__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1303__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1304__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit1;

llvm_cbe__2e_loopexit1:
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_6_2e_0 = llvm_cbe__2e_sroa_2e_6_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0 = llvm_cbe__2e_sroa_2e_4_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0 = llvm_cbe__2e_sroa_2e_2_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_0_2e_0 = llvm_cbe__2e_sroa_2e_0_2e_0__PHI_TEMPORARY;
  _1302 = _1302__PHI_TEMPORARY;
  _1303 = _1303__PHI_TEMPORARY;
  _1304 = _1304__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_14(llvm_ctor_unnamed_15(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, 0, 0, 0, ((void*)/*NULL*/0)), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0));
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__2e_sroa_2e_0_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = llvm_cbe__2e_sroa_2e_2_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__2e_sroa_2e_4_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = llvm_cbe__2e_sroa_2e_6_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert.field0.field5 = (_1278 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert.field1.field0 = _1303;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert = llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert.field1.field1 = _1304;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert = llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert.field2.field0 = _1302;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert = llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert.field2.field1 = _1304;
  return llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;
}


static struct l_unnamed_16 augmented__ZZZ21rk_epinow2_status_rawENK3_EC__0clEvENKUlvE16_clEv(void* _1310, void* llvm_cbe__27_) {
  void* llvm_cbe__27_mi;
  void* _1311;
  void* _1312;
  void* llvm_cbe__27_ipl;
  void* _1313;
  uint32_t _1314;
  void* _1315;
  void* llvm_cbe__27_ipl16;
  void* _1316;
  void* _1317;
  void* llvm_cbe__27_ipl14;
  void* _1318;
  double _1319;
  void* _1320;
  uint64_t _1321;
  void* llvm_cbe_calloc;
  void* _1322;
  uint64_t _1323;
  void* llvm_cbe__27_mi20;
  void* _1324;
  void* llvm_cbe__27_ipg17;
  void* _1325;
  void* llvm_cbe__27_ipl19;
  void* _1326;
  void* _1327;
  void* _1328;
  void* llvm_cbe__27_ipl22_cache_2e_0;
  void* llvm_cbe__27_ipl22_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__27_ipl23_cache_2e_0;
  void* llvm_cbe__27_ipl23_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe_subcache_cache_2e_0;
  void* llvm_cbe_subcache_cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache_2e_0;
  void* llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache27_2e_0;
  void* llvm_cbe__cache27_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache29_2e_0;
  void* llvm_cbe__cache29_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache31_2e_0;
  void* llvm_cbe__cache31_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache33_2e_0;
  void* llvm_cbe__cache33_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache35_2e_0;
  void* llvm_cbe__cache35_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache37_2e_0;
  void* llvm_cbe__cache37_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache39_2e_0;
  void* llvm_cbe__cache39_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache41_2e_0;
  void* llvm_cbe__cache41_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__cache43_2e_0;
  void* llvm_cbe__cache43_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv;
  uint64_t llvm_cbe_iv__PHI_TEMPORARY;
  void* _1329;
  void* _1329__PHI_TEMPORARY;
  void* _1330;
  void* _1330__PHI_TEMPORARY;
  uint64_t llvm_cbe_iv_2e_next;
  uint64_t _1331;
  uint64_t _1332;
  uint64_t _1333;
  uint64_t _1334;
  void* _1335;
  uint64_t _1336;
  void* _1337;
  void* _1338;
  void* _1339;
  void* _1340;
  void* _1341;
  void* _1342;
  void* _1343;
  void* _1344;
  void* _1345;
  void* _1346;
  void* _1347;
  void* _1348;
  void* _1349;
  void* _1349__PHI_TEMPORARY;
  void* _1350;
  void* _1350__PHI_TEMPORARY;
  void* _1351;
  void* _1351__PHI_TEMPORARY;
  void* _1352;
  void* _1352__PHI_TEMPORARY;
  void* _1353;
  void* _1353__PHI_TEMPORARY;
  void* _1354;
  void* _1354__PHI_TEMPORARY;
  void* _1355;
  void* _1355__PHI_TEMPORARY;
  void* _1356;
  void* _1356__PHI_TEMPORARY;
  void* _1357;
  void* _1357__PHI_TEMPORARY;
  void* _1358;
  void* _1358__PHI_TEMPORARY;
  void* _1359;
  void* _1359__PHI_TEMPORARY;
  void* _1360;
  void* _1360__PHI_TEMPORARY;
  void* _1361;
  void* _1361__PHI_TEMPORARY;
  uint64_t _1362;
  void* _1363;
  uint64_t _1364;
  uint64_t _1365;
  llvm_cbe_bool _1366;
  void* llvm_cbe__27_ipl22;
  void* _1367;
  void* _1368;
  double _1369;
  uint64_t _1370;
  void* _1371;
  uint64_t _1372;
  double _1373;
  uint32_t _1374;
  uint64_t _1375;
  double _1376;
  uint32_t _1377;
  double _1378;
  double _1379;
  double _1380;
  double _1381;
  double _1382;
  llvmBitCastUnion _1383__BITCAST_TEMPORARY;
  double _1384;
  double _1385;
  double llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;
  double llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;
  llvm_cbe_bool llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;
  double llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  double _1386;
  double _1386__PHI_TEMPORARY;
  struct l_unnamed_18 _1387;
  struct l_unnamed_18 _1388;
  struct l_unnamed_18 _1389;
  struct l_unnamed_18 _1390;
  struct l_unnamed_18 llvm_cbe_subcache;
  void* llvm_cbe__27_ipl23;
  void* _1391;
  void* _1392;
  void* _1392__PHI_TEMPORARY;
  void* _1393;
  void* _1393__PHI_TEMPORARY;
  double _1394;
  double _1394__PHI_TEMPORARY;
  uint32_t _1395;
  void* llvm_cbe__2e_sroa_2e_42_2e_0;
  void* llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_40_2e_0;
  void* llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_38_2e_0;
  void* llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_36_2e_0;
  void* llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  uint64_t llvm_cbe__2e_sroa_2e_34_2e_0;
  uint64_t llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  double llvm_cbe__2e_sroa_2e_32_2e_0;
  double llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_30_2e_0;
  void* llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_44_2e_0;
  void* llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_46_2e_0;
  void* llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_24_2e_0;
  void* llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_22_2e_0;
  void* llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_20_2e_0;
  void* llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_18_2e_0;
  void* llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_16_2e_0;
  void* llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_14_2e_0;
  void* llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_12_2e_0;
  void* llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_10_2e_0;
  void* llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_8_2e_0;
  void* llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_48_2e_0;
  void* llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_50_2e_0;
  void* llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_52_2e_0;
  void* llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY;
  void* llvm_cbe__2e_sroa_2e_54_2e_0;
  void* llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY;
  void* _1396;
  void* _1396__PHI_TEMPORARY;
  void* _1397;
  void* _1397__PHI_TEMPORARY;
  uint64_t _1398;
  uint64_t _1398__PHI_TEMPORARY;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_20_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_21_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_22_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_23_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_24_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_25_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_26_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_0_2e_27_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  struct l_unnamed_16 llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;

  llvm_cbe__27_mi =  /*tail*/ malloc(8);
  __UNALIGNED_LOAD__(uint64_t, 1, llvm_cbe__27_mi) = 0;
  _1311 =  /*tail*/ malloc(8);
  _1312 =  /*tail*/ malloc(8);
  llvm_cbe__27_ipl = *(void**)llvm_cbe__27_;
  _1313 = *(void**)_1310;
  _1314 = *(uint32_t*)_1313;
  if ((_1314 == 0u)) {
    goto _1399;
  } else {
    _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1398__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_1399:
  _1315 = *(void**)(((&((uint8_t*)_1310)[((int64_t)8)])));
  llvm_cbe__27_ipl16 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)16)])));
  _1316 = *(void**)(((&((uint8_t*)_1310)[((int64_t)16)])));
  _1317 = *(void**)(((&((uint8_t*)_1310)[((int64_t)24)])));
  llvm_cbe__27_ipl14 = *(void**)(((&((uint8_t*)llvm_cbe__27_)[((int64_t)32)])));
  _1318 = *(void**)(((&((uint8_t*)_1310)[((int64_t)32)])));
  _1319 = *(double*)_1318;
  _1320 = ((&((uint8_t*)_1315)[((int64_t)8)]));
  _1321 = *(uint64_t*)_1320;
  if ((((uint64_t)_1321) > ((uint64_t)UINT64_C(2305843009213693951)))) {
    goto _1400;
  } else {
    goto _1401;
  }

_1401:
  if ((_1321 == UINT64_C(0))) {
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
    _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1398__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    goto _1402;
  }

_1402:
  llvm_cbe_calloc =  /*tail*/ calloc(1, 16);
  _1322 =  /*tail*/ malloc(16);
  _1323 = _1321 << 3;
  llvm_cbe__27_mi20 =  /*tail*/ calloc(1, _1323);
  _1324 =  /*tail*/ calloc(1, _1323);
  *(void**)llvm_cbe_calloc = llvm_cbe__27_mi20;
  *(void**)_1322 = _1324;
  llvm_cbe__27_ipg17 = ((&((uint8_t*)llvm_cbe__27_ipl)[((int64_t)8)]));
  _1325 = ((&((uint8_t*)_1313)[((int64_t)8)]));
  llvm_cbe__27_ipl19 = *(void**)llvm_cbe__27_ipg17;
  _1326 = *(void**)_1325;
  *(void**)(((&((uint8_t*)llvm_cbe_calloc)[((int64_t)8)]))) = llvm_cbe__27_ipl19;
  *(void**)(((&((uint8_t*)_1322)[((int64_t)8)]))) = _1326;
  *(void**)llvm_cbe__27_ipg17 = llvm_cbe_calloc;
  *(void**)_1325 = _1322;
  _1327 = ((&((uint8_t*)_1317)[((int64_t)8)]));
  _1328 = ((&((uint8_t*)_1316)[((int64_t)8)]));
  llvm_cbe__27_ipl22_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__27_ipl23_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_subcache_cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache27_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache29_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache31_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache33_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache35_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache37_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache39_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache41_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe__cache43_2e_0__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  llvm_cbe_iv__PHI_TEMPORARY = 0;   /* for PHI node */
  _1329__PHI_TEMPORARY = llvm_cbe__27_ipl;   /* for PHI node */
  _1330__PHI_TEMPORARY = _1313;   /* for PHI node */
  goto _1403;

_1400:
  *(uint32_t*)llvm_cbe__27_ipl = 2;
  *(uint32_t*)_1313 = 2;
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
  _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1398__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

  do {     /* Syntactic loop '' to make GCC happy */
_1403:
  llvm_cbe__27_ipl22_cache_2e_0 = llvm_cbe__27_ipl22_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__27_ipl23_cache_2e_0 = llvm_cbe__27_ipl23_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe_subcache_cache_2e_0 = llvm_cbe_subcache_cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache_2e_0 = llvm_cbe__cache_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache27_2e_0 = llvm_cbe__cache27_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache29_2e_0 = llvm_cbe__cache29_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache31_2e_0 = llvm_cbe__cache31_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache33_2e_0 = llvm_cbe__cache33_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache35_2e_0 = llvm_cbe__cache35_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache37_2e_0 = llvm_cbe__cache37_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache39_2e_0 = llvm_cbe__cache39_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache41_2e_0 = llvm_cbe__cache41_2e_0__PHI_TEMPORARY;
  llvm_cbe__cache43_2e_0 = llvm_cbe__cache43_2e_0__PHI_TEMPORARY;
  llvm_cbe_iv = llvm_cbe_iv__PHI_TEMPORARY;
  _1329 = _1329__PHI_TEMPORARY;
  _1330 = _1330__PHI_TEMPORARY;
  llvm_cbe_iv_2e_next = llvm_add_u64(llvm_cbe_iv, 1);
  _1331 =  /*tail*/ llvm_OC_ctpop_OC_i64(llvm_cbe_iv_2e_next);
  if ((((llvm_cbe_iv & 1) == UINT64_C(0)) & (((uint64_t)_1331) < ((uint64_t)UINT64_C(3))))) {
    goto llvm_cbe_grow_2e_i23;
  } else {
    goto llvm_cbe___enzyme_exponentialallocation_2e_exit22;
  }

llvm_cbe___enzyme_exponentialallocation_2e_exit22:
  *(void**)(((&((void**)llvm_cbe__cache_2e_0)[((int64_t)llvm_cbe_iv)]))) = _1330;
  _1349__PHI_TEMPORARY = llvm_cbe__27_ipl23_cache_2e_0;   /* for PHI node */
  _1350__PHI_TEMPORARY = llvm_cbe__cache_2e_0;   /* for PHI node */
  _1351__PHI_TEMPORARY = llvm_cbe__cache29_2e_0;   /* for PHI node */
  _1352__PHI_TEMPORARY = llvm_cbe__cache33_2e_0;   /* for PHI node */
  _1353__PHI_TEMPORARY = llvm_cbe__cache37_2e_0;   /* for PHI node */
  _1354__PHI_TEMPORARY = llvm_cbe__cache41_2e_0;   /* for PHI node */
  _1355__PHI_TEMPORARY = llvm_cbe__cache43_2e_0;   /* for PHI node */
  _1356__PHI_TEMPORARY = llvm_cbe__cache39_2e_0;   /* for PHI node */
  _1357__PHI_TEMPORARY = llvm_cbe__cache35_2e_0;   /* for PHI node */
  _1358__PHI_TEMPORARY = llvm_cbe__cache31_2e_0;   /* for PHI node */
  _1359__PHI_TEMPORARY = llvm_cbe__cache27_2e_0;   /* for PHI node */
  _1360__PHI_TEMPORARY = llvm_cbe_subcache_cache_2e_0;   /* for PHI node */
  _1361__PHI_TEMPORARY = llvm_cbe__27_ipl22_cache_2e_0;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit24;

llvm_cbe_grow_2e_i23:
  _1332 =  /*tail*/ llvm_OC_ctlz_OC_i64(llvm_cbe_iv_2e_next, 1);
  _1333 = llvm_sub_u64(64, _1332);
  _1334 = 1 << _1333;
  _1335 =  /*tail*/ realloc(llvm_cbe__cache43_2e_0, _1334);
  _1336 = 8 << _1333;
  _1337 =  /*tail*/ realloc(llvm_cbe__cache41_2e_0, _1336);
  _1338 =  /*tail*/ realloc(llvm_cbe__cache39_2e_0, _1336);
  _1339 =  /*tail*/ realloc(llvm_cbe__cache37_2e_0, _1336);
  _1340 =  /*tail*/ realloc(llvm_cbe__cache35_2e_0, _1334);
  _1341 =  /*tail*/ realloc(llvm_cbe__cache33_2e_0, _1336);
  _1342 =  /*tail*/ realloc(llvm_cbe__cache31_2e_0, _1334);
  _1343 =  /*tail*/ realloc(llvm_cbe__cache29_2e_0, _1336);
  _1344 =  /*tail*/ realloc(llvm_cbe__cache27_2e_0, _1334);
  _1345 =  /*tail*/ realloc(llvm_cbe__cache_2e_0, _1336);
  *(void**)(((&((void**)_1345)[((int64_t)llvm_cbe_iv)]))) = _1330;
  _1346 =  /*tail*/ realloc(llvm_cbe_subcache_cache_2e_0, (40 << _1333));
  _1347 =  /*tail*/ realloc(llvm_cbe__27_ipl23_cache_2e_0, _1336);
  _1348 =  /*tail*/ realloc(llvm_cbe__27_ipl22_cache_2e_0, _1336);
  _1349__PHI_TEMPORARY = _1347;   /* for PHI node */
  _1350__PHI_TEMPORARY = _1345;   /* for PHI node */
  _1351__PHI_TEMPORARY = _1343;   /* for PHI node */
  _1352__PHI_TEMPORARY = _1341;   /* for PHI node */
  _1353__PHI_TEMPORARY = _1339;   /* for PHI node */
  _1354__PHI_TEMPORARY = _1337;   /* for PHI node */
  _1355__PHI_TEMPORARY = _1335;   /* for PHI node */
  _1356__PHI_TEMPORARY = _1338;   /* for PHI node */
  _1357__PHI_TEMPORARY = _1340;   /* for PHI node */
  _1358__PHI_TEMPORARY = _1342;   /* for PHI node */
  _1359__PHI_TEMPORARY = _1344;   /* for PHI node */
  _1360__PHI_TEMPORARY = _1346;   /* for PHI node */
  _1361__PHI_TEMPORARY = _1348;   /* for PHI node */
  goto llvm_cbe___enzyme_exponentialallocation_2e_exit24;

llvm_cbe___enzyme_exponentialallocation_2e_exit24:
  _1349 = _1349__PHI_TEMPORARY;
  _1350 = _1350__PHI_TEMPORARY;
  _1351 = _1351__PHI_TEMPORARY;
  _1352 = _1352__PHI_TEMPORARY;
  _1353 = _1353__PHI_TEMPORARY;
  _1354 = _1354__PHI_TEMPORARY;
  _1355 = _1355__PHI_TEMPORARY;
  _1356 = _1356__PHI_TEMPORARY;
  _1357 = _1357__PHI_TEMPORARY;
  _1358 = _1358__PHI_TEMPORARY;
  _1359 = _1359__PHI_TEMPORARY;
  _1360 = _1360__PHI_TEMPORARY;
  _1361 = _1361__PHI_TEMPORARY;
  _1362 = *(uint64_t*)_1327;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1359)[((int64_t)llvm_cbe_iv)]))) = (((int64_t)llvm_cbe_iv) >= ((int64_t)_1362));
  if ((((int64_t)llvm_cbe_iv) >= ((int64_t)_1362))) {
    goto _1404;
  } else {
    goto _1405;
  }

_1405:
  _1363 = *(void**)_1317;
  _1364 = *(uint64_t*)(((&((uint8_t*)(((&((uint64_t*)_1363)[((int64_t)llvm_cbe_iv_2e_next)]))))[((int64_t)-8)])));
  *(uint64_t*)(((&((uint64_t*)_1351)[((int64_t)llvm_cbe_iv)]))) = _1364;
  _1365 = *(uint64_t*)_1328;
  _1366 = llvm_select_llvm_cbe_bool((((int64_t)_1364) < ((int64_t)UINT64_C(1))), 1, (((int64_t)_1364) > ((int64_t)_1365)));
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1358)[((int64_t)llvm_cbe_iv)]))) = _1366;
  if (_1366) {
    goto _1406;
  } else {
    goto _1407;
  }

_1407:
  llvm_cbe__27_ipl22 = *(void**)llvm_cbe__27_ipl16;
  *(void**)(((&((void**)_1361)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe__27_ipl22;
  _1367 = *(void**)_1316;
  _1368 = ((&((uint8_t*)(((&((double*)_1367)[((int64_t)_1364)]))))[((int64_t)-8)]));
  *(void**)(((&((void**)_1352)[((int64_t)llvm_cbe_iv)]))) = _1368;
  _1369 = *(double*)_1368;
  _1370 = *(uint64_t*)_1320;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1357)[((int64_t)llvm_cbe_iv)]))) = (((int64_t)llvm_cbe_iv) >= ((int64_t)_1370));
  if ((((int64_t)llvm_cbe_iv) >= ((int64_t)_1370))) {
    goto _1408;
  } else {
    goto _1409;
  }

_1409:
  _1371 = *(void**)_1315;
  _1372 = *(uint64_t*)(((&((uint8_t*)(((&((uint64_t*)_1371)[((int64_t)llvm_cbe_iv_2e_next)]))))[((int64_t)-8)])));
  *(uint64_t*)_1312 = _1372;
  *(double*)_1311 = _1369;
  *(uint64_t*)(((&((uint64_t*)_1353)[((int64_t)llvm_cbe_iv)]))) = _1372;
  if ((((int64_t)_1372) > ((int64_t)UINT64_C(18446744073709551615)))) {
    goto _1410;
  } else {
    _1392__PHI_TEMPORARY = _1329;   /* for PHI node */
    _1393__PHI_TEMPORARY = _1330;   /* for PHI node */
    _1394__PHI_TEMPORARY = (*(double*)&FPConstant2);   /* for PHI node */
    goto _1411;
  }

_1410:
  if ((_1372 == UINT64_C(0))) {
    goto _1412;
  } else {
    goto _1413;
  }

_1413:
  _1374 = *(uint32_t*)_1330;
  if ((_1374 == 0u)) {
    goto _1414;
  } else {
    _1386__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit;
  }

_1414:
  _1375 = *(uint64_t*)_1312;
  if ((llvm_fcmp_olt(_1369, 0))) {
    goto _1415;
  } else {
    goto _1416;
  }

_1416:
  _1376 =  /*tail*/ log(_1369);
  _1377 = *(uint32_t*)_1330;
  if ((_1377 == 0u)) {
    goto _1417;
  } else {
    llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY = 0;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = _1369;   /* for PHI node */
    _1386__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit;
  }

_1417:
  _1378 = ((double)(int64_t)_1375);
  _1379 = (_1376 * _1378) - _1369;
  _1380 = _1378 + 1;
  _1381 =  /*tail*/ llvm_OC_floor_OC_f64(_1380);
  if (((llvm_fcmp_olt(_1380, 0)) & (llvm_fcmp_une(_1381, _1380)))) {
    goto _1418;
  } else {
    goto _1419;
  }

_1418:
  _1382 =  /*tail*/ tgamma(_1380);
  if ((((int64_t)((_1383__BITCAST_TEMPORARY.Double = _1382, _1383__BITCAST_TEMPORARY.Int64))) < ((int64_t)UINT64_C(0)))) {
    goto _1420;
  } else {
    goto _1419;
  }

_1419:
  _1384 =  /*tail*/ lgamma(_1380);
  _1385 = _1379 - _1384;
  llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY = _1378;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = _1369;   /* for PHI node */
  _1386__PHI_TEMPORARY = _1385;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit;

_1420:
  *(uint32_t*)_1329 = 4;
  *(uint32_t*)_1330 = 4;
  llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY = _1378;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY = 1;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = _1369;   /* for PHI node */
  _1386__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit;

_1415:
  *(uint32_t*)_1329 = 4;
  *(uint32_t*)_1330 = 4;
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY = _1369;   /* for PHI node */
  _1386__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit;

llvm_cbe_augmented__ZZZZZ21rk_epinow2_status_rawENK3_24__0clEvENKUlvE16_clEvENKUlvE_clEvENKUlvE2_clEv_2e_exit:
  llvm_cbe__2e_sroa_2e_6_2e_0_2e_i = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_4_2e_0_2e_i = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_2_2e_0_2e_i = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i__PHI_TEMPORARY;
  _1386 = _1386__PHI_TEMPORARY;
  _1387 = llvm_ctor_unnamed_18(0, 0, 0, 0, 0);
  _1387.field0 = (_1374 == 0u);
  _1388 = _1387;
  _1388.field1 = llvm_cbe__2e_sroa_2e_2_2e_0_2e_i;
  _1389 = _1388;
  _1389.field2 = llvm_cbe__2e_sroa_2e_4_2e_0_2e_i;
  _1390 = _1389;
  _1390.field3 = llvm_cbe__2e_sroa_2e_6_2e_0_2e_i;
  llvm_cbe_subcache = _1390;
  llvm_cbe_subcache.field4 = 1;
  llvm_cbe__27_ipl23 = *(void**)llvm_cbe__27_;
  *(void**)(((&((void**)_1349)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe__27_ipl23;
  *(struct l_unnamed_18*)(((&((struct l_unnamed_18*)_1360)[((int64_t)llvm_cbe_iv)]))) = llvm_cbe_subcache;
  _1391 = *(void**)_1310;
  _1392__PHI_TEMPORARY = llvm_cbe__27_ipl23;   /* for PHI node */
  _1393__PHI_TEMPORARY = _1391;   /* for PHI node */
  _1394__PHI_TEMPORARY = _1386;   /* for PHI node */
  goto _1411;

_1412:
  _1373 = -(_1369);
  _1392__PHI_TEMPORARY = _1329;   /* for PHI node */
  _1393__PHI_TEMPORARY = _1330;   /* for PHI node */
  _1394__PHI_TEMPORARY = _1373;   /* for PHI node */
  goto _1411;

_1411:
  _1392 = _1392__PHI_TEMPORARY;
  _1393 = _1393__PHI_TEMPORARY;
  _1394 = _1394__PHI_TEMPORARY;
  *(void**)(((&((void**)_1356)[((int64_t)llvm_cbe_iv)]))) = _1393;
  *(double*)(((&((double*)_1354)[((int64_t)llvm_cbe_iv)]))) = _1394;
  _1395 = *(uint32_t*)_1393;
  *(llvm_cbe_bool*)(((&((llvm_cbe_bool*)_1355)[((int64_t)llvm_cbe_iv)]))) = (_1395 == 0u);
  if ((_1395 == 0u)) {
    goto _1421;
  } else {
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1322;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1324;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
    _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
    _1398__PHI_TEMPORARY = 0;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  }

_1421:
  *(double*)(((&((double*)_1324)[((int64_t)llvm_cbe_iv)]))) = (_1319 * _1394);
  if ((llvm_cbe_iv_2e_next == _1321)) {
    llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1322;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1324;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
    llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
    _1396__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
    _1397__PHI_TEMPORARY = _1324;   /* for PHI node */
    _1398__PHI_TEMPORARY = _1321;   /* for PHI node */
    goto llvm_cbe__2e_loopexit;
  } else {
    llvm_cbe__27_ipl22_cache_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
    llvm_cbe__27_ipl23_cache_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
    llvm_cbe_subcache_cache_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
    llvm_cbe__cache_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
    llvm_cbe__cache27_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
    llvm_cbe__cache29_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
    llvm_cbe__cache31_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
    llvm_cbe__cache33_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
    llvm_cbe__cache35_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
    llvm_cbe__cache37_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
    llvm_cbe__cache39_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
    llvm_cbe__cache41_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
    llvm_cbe__cache43_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
    llvm_cbe_iv__PHI_TEMPORARY = llvm_cbe_iv_2e_next;   /* for PHI node */
    _1329__PHI_TEMPORARY = _1392;   /* for PHI node */
    _1330__PHI_TEMPORARY = _1393;   /* for PHI node */
    goto _1403;
  }

  } while (1); /* end of syntactic loop '' */
_1404:
  *(uint32_t*)_1329 = 3;
  *(uint32_t*)_1330 = 3;
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1322;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1324;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
  _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1398__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

_1406:
  *(uint32_t*)_1329 = 3;
  *(uint32_t*)_1330 = 3;
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1322;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1324;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
  _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1398__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

_1408:
  *(uint32_t*)_1329 = 3;
  *(uint32_t*)_1330 = 3;
  llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY = _1358;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY = _1351;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY = _1359;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY = _1350;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY = _1321;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY = _1319;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY = _1318;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY = _1352;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY = _1357;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY = _1360;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY = _1349;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY = _1361;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY = _1322;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY = llvm_cbe_calloc;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY = _1324;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY = llvm_cbe__27_mi20;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl16;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY = llvm_cbe__27_ipl14;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY = _1353;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY = _1356;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY = _1354;   /* for PHI node */
  llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY = _1355;   /* for PHI node */
  _1396__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1397__PHI_TEMPORARY = ((void*)/*NULL*/0);   /* for PHI node */
  _1398__PHI_TEMPORARY = 0;   /* for PHI node */
  goto llvm_cbe__2e_loopexit;

llvm_cbe__2e_loopexit:
  llvm_cbe__2e_sroa_2e_42_2e_0 = llvm_cbe__2e_sroa_2e_42_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_40_2e_0 = llvm_cbe__2e_sroa_2e_40_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_38_2e_0 = llvm_cbe__2e_sroa_2e_38_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_36_2e_0 = llvm_cbe__2e_sroa_2e_36_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_34_2e_0 = llvm_cbe__2e_sroa_2e_34_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_32_2e_0 = llvm_cbe__2e_sroa_2e_32_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_30_2e_0 = llvm_cbe__2e_sroa_2e_30_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_44_2e_0 = llvm_cbe__2e_sroa_2e_44_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_46_2e_0 = llvm_cbe__2e_sroa_2e_46_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_24_2e_0 = llvm_cbe__2e_sroa_2e_24_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_22_2e_0 = llvm_cbe__2e_sroa_2e_22_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_20_2e_0 = llvm_cbe__2e_sroa_2e_20_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_18_2e_0 = llvm_cbe__2e_sroa_2e_18_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_16_2e_0 = llvm_cbe__2e_sroa_2e_16_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_14_2e_0 = llvm_cbe__2e_sroa_2e_14_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_12_2e_0 = llvm_cbe__2e_sroa_2e_12_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_10_2e_0 = llvm_cbe__2e_sroa_2e_10_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_8_2e_0 = llvm_cbe__2e_sroa_2e_8_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_48_2e_0 = llvm_cbe__2e_sroa_2e_48_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_50_2e_0 = llvm_cbe__2e_sroa_2e_50_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_52_2e_0 = llvm_cbe__2e_sroa_2e_52_2e_0__PHI_TEMPORARY;
  llvm_cbe__2e_sroa_2e_54_2e_0 = llvm_cbe__2e_sroa_2e_54_2e_0__PHI_TEMPORARY;
  _1396 = _1396__PHI_TEMPORARY;
  _1397 = _1397__PHI_TEMPORARY;
  _1398 = _1398__PHI_TEMPORARY;
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert = llvm_ctor_unnamed_16(llvm_ctor_unnamed_17(((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), 0, ((void*)/*NULL*/0), 0, 0, ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0), ((void*)/*NULL*/0)), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0), llvm_ctor_unnamed_1(((void*)/*NULL*/0), 0));
  llvm_cbe__2e_fca_2e_0_2e_0_2e_insert.field0.field0 = llvm_cbe__27_ipl;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert = llvm_cbe__2e_fca_2e_0_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_1_2e_insert.field0.field1 = _1312;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert = llvm_cbe__2e_fca_2e_0_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_2_2e_insert.field0.field2 = llvm_cbe__27_mi;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert = llvm_cbe__2e_fca_2e_0_2e_2_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_3_2e_insert.field0.field3 = _1311;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert = llvm_cbe__2e_fca_2e_0_2e_3_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_4_2e_insert.field0.field4 = llvm_cbe__2e_sroa_2e_8_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert = llvm_cbe__2e_fca_2e_0_2e_4_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_5_2e_insert.field0.field5 = llvm_cbe__2e_sroa_2e_10_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert = llvm_cbe__2e_fca_2e_0_2e_5_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_6_2e_insert.field0.field6 = llvm_cbe__2e_sroa_2e_12_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert = llvm_cbe__2e_fca_2e_0_2e_6_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_7_2e_insert.field0.field7 = llvm_cbe__2e_sroa_2e_14_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert = llvm_cbe__2e_fca_2e_0_2e_7_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_8_2e_insert.field0.field8 = llvm_cbe__2e_sroa_2e_16_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert = llvm_cbe__2e_fca_2e_0_2e_8_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_9_2e_insert.field0.field9 = llvm_cbe__2e_sroa_2e_18_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert = llvm_cbe__2e_fca_2e_0_2e_9_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_10_2e_insert.field0.field10 = llvm_cbe__2e_sroa_2e_20_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert = llvm_cbe__2e_fca_2e_0_2e_10_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_11_2e_insert.field0.field11 = llvm_cbe__2e_sroa_2e_22_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert = llvm_cbe__2e_fca_2e_0_2e_11_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_12_2e_insert.field0.field12 = llvm_cbe__2e_sroa_2e_24_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert = llvm_cbe__2e_fca_2e_0_2e_12_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_13_2e_insert.field0.field13 = _1313;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert = llvm_cbe__2e_fca_2e_0_2e_13_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_14_2e_insert.field0.field14 = (_1314 == 0u);
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert = llvm_cbe__2e_fca_2e_0_2e_14_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_15_2e_insert.field0.field15 = llvm_cbe__2e_sroa_2e_30_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert = llvm_cbe__2e_fca_2e_0_2e_15_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_16_2e_insert.field0.field16 = llvm_cbe__2e_sroa_2e_32_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert = llvm_cbe__2e_fca_2e_0_2e_16_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_17_2e_insert.field0.field17 = llvm_cbe__2e_sroa_2e_34_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert = llvm_cbe__2e_fca_2e_0_2e_17_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_18_2e_insert.field0.field18 = llvm_cbe__2e_sroa_2e_36_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert = llvm_cbe__2e_fca_2e_0_2e_18_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_19_2e_insert.field0.field19 = llvm_cbe__2e_sroa_2e_38_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_20_2e_insert = llvm_cbe__2e_fca_2e_0_2e_19_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_20_2e_insert.field0.field20 = llvm_cbe__2e_sroa_2e_40_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_21_2e_insert = llvm_cbe__2e_fca_2e_0_2e_20_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_21_2e_insert.field0.field21 = llvm_cbe__2e_sroa_2e_42_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_22_2e_insert = llvm_cbe__2e_fca_2e_0_2e_21_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_22_2e_insert.field0.field22 = llvm_cbe__2e_sroa_2e_44_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_23_2e_insert = llvm_cbe__2e_fca_2e_0_2e_22_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_23_2e_insert.field0.field23 = llvm_cbe__2e_sroa_2e_46_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_24_2e_insert = llvm_cbe__2e_fca_2e_0_2e_23_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_24_2e_insert.field0.field24 = llvm_cbe__2e_sroa_2e_48_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_25_2e_insert = llvm_cbe__2e_fca_2e_0_2e_24_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_25_2e_insert.field0.field25 = llvm_cbe__2e_sroa_2e_50_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_26_2e_insert = llvm_cbe__2e_fca_2e_0_2e_25_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_26_2e_insert.field0.field26 = llvm_cbe__2e_sroa_2e_52_2e_0;
  llvm_cbe__2e_fca_2e_0_2e_27_2e_insert = llvm_cbe__2e_fca_2e_0_2e_26_2e_insert;
  llvm_cbe__2e_fca_2e_0_2e_27_2e_insert.field0.field27 = llvm_cbe__2e_sroa_2e_54_2e_0;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert = llvm_cbe__2e_fca_2e_0_2e_27_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_0_2e_insert.field1.field0 = _1397;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert = llvm_cbe__2e_fca_2e_1_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_1_2e_1_2e_insert.field1.field1 = _1398;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert = llvm_cbe__2e_fca_2e_1_2e_1_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_0_2e_insert.field2.field0 = _1396;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert = llvm_cbe__2e_fca_2e_2_2e_0_2e_insert;
  llvm_cbe__2e_fca_2e_2_2e_1_2e_insert.field2.field1 = _1398;
  return llvm_cbe__2e_fca_2e_2_2e_1_2e_insert;
}

