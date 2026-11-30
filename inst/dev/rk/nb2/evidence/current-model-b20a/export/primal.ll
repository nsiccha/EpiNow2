; ModuleID = '/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a/enzyme-wrapper.cpp'
source_filename = "/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a/enzyme-wrapper.cpp"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

%"struct.rk_cpp::range" = type { i64, i64 }
%"struct.rk_cpp::context" = type { i32, ptr }

$_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_ = comdat any

$_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E = comdat any

$_ZN6rk_cpp12array_valuesIdEENS_5arrayIT_EERNS_7contextESt16initializer_listIS2_E = comdat any

$_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl = comdat any

$_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_ = comdat any

@enzyme_dup = external local_unnamed_addr global i32, align 4
@enzyme_const = external local_unnamed_addr global i32, align 4

; Function Attrs: mustprogress uwtable
define dso_local i32 @rk_epinow2_nb2_status_raw(ptr noundef readonly captures(address_is_null) %0, i64 noundef %1, ptr noundef readonly captures(address_is_null) %2, i64 noundef %3, ptr noundef readonly captures(address_is_null) %4, i64 noundef %5, ptr noundef readonly captures(address_is_null) %6, i64 noundef %7, i64 noundef %8, i64 noundef %9, double noundef %10, double noundef %11, double noundef %12, i64 noundef %13, double noundef %14, i64 noundef %15, double noundef %16, i64 noundef %17, ptr noundef readonly captures(address_is_null) %18, i64 noundef %19, i64 noundef %20, ptr noundef readonly captures(address_is_null) %21, i64 noundef %22, double noundef %23, i1 noundef zeroext %24, i64 noundef %25, double noundef %26, i1 noundef zeroext %27, i64 noundef %28, double noundef %29, double noundef %30, double noundef %31, double noundef %32, i1 noundef zeroext %33, double noundef %34, double noundef %35, i64 noundef %36, double noundef %37, i1 noundef zeroext %38, ptr noundef writeonly captures(address_is_null) %39) local_unnamed_addr #0 personality ptr @__gxx_personality_v0 {
  %41 = alloca [2 x double], align 8
  %42 = alloca [1 x double], align 8
  %43 = alloca [2 x double], align 8
  %44 = alloca %"struct.rk_cpp::range", align 8
  %45 = alloca %"struct.rk_cpp::context", align 8
  %46 = icmp eq ptr %39, null
  br i1 %46, label %1783, label %47

47:                                               ; preds = %40
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %45) #13
  call void @llvm.memset.p0.i64(ptr noundef nonnull align 8 dereferenceable(16) %45, i8 0, i64 16, i1 false)
  %48 = icmp slt i64 %1, 0
  br i1 %48, label %53, label %49

49:                                               ; preds = %47
  %50 = icmp ne i64 %1, 0
  %51 = icmp eq ptr %0, null
  %52 = and i1 %51, %50
  br i1 %52, label %53, label %54

53:                                               ; preds = %49, %47
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

54:                                               ; preds = %49
  %55 = icmp slt i64 %3, 0
  br i1 %55, label %60, label %56

56:                                               ; preds = %54
  %57 = icmp ne i64 %3, 0
  %58 = icmp eq ptr %2, null
  %59 = and i1 %58, %57
  br i1 %59, label %60, label %61

60:                                               ; preds = %56, %54
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

61:                                               ; preds = %56
  %62 = icmp slt i64 %5, 0
  br i1 %62, label %67, label %63

63:                                               ; preds = %61
  %64 = icmp ne i64 %5, 0
  %65 = icmp eq ptr %4, null
  %66 = and i1 %65, %64
  br i1 %66, label %67, label %68

67:                                               ; preds = %63, %61
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

68:                                               ; preds = %63
  %69 = icmp slt i64 %7, 0
  br i1 %69, label %74, label %70

70:                                               ; preds = %68
  %71 = icmp ne i64 %7, 0
  %72 = icmp eq ptr %6, null
  %73 = and i1 %72, %71
  br i1 %73, label %74, label %75

74:                                               ; preds = %70, %68
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

75:                                               ; preds = %70
  %76 = icmp slt i64 %19, 0
  br i1 %76, label %81, label %77

77:                                               ; preds = %75
  %78 = icmp ne i64 %19, 0
  %79 = icmp eq ptr %18, null
  %80 = and i1 %79, %78
  br i1 %80, label %81, label %82

81:                                               ; preds = %77, %75
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

82:                                               ; preds = %77
  %83 = icmp slt i64 %22, 0
  br i1 %83, label %88, label %84

84:                                               ; preds = %82
  %85 = icmp ne i64 %22, 0
  %86 = icmp eq ptr %21, null
  %87 = and i1 %86, %85
  br i1 %87, label %88, label %89

88:                                               ; preds = %84, %82
  store i32 1, ptr %45, align 8, !tbaa !5
  br label %1771

89:                                               ; preds = %84
  %90 = icmp sgt i64 %17, 0
  %91 = add nuw i64 %17, 3
  %92 = select i1 %90, i64 %91, i64 2
  br i1 %24, label %93, label %166

93:                                               ; preds = %89
  %94 = xor i1 %33, true
  %95 = sext i1 %94 to i64
  %96 = add i64 %28, %20
  %97 = select i1 %27, i64 %96, i64 %8
  %98 = add i64 %97, %95
  %99 = icmp ugt i64 %92, 9223372036854775806
  %100 = icmp uge i64 %92, %1
  %101 = or i1 %99, %100
  br i1 %101, label %102, label %103

102:                                              ; preds = %93
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

103:                                              ; preds = %93
  %104 = getelementptr double, ptr %0, i64 %92
  %105 = load double, ptr %104, align 8, !tbaa !12
  %106 = tail call double @exp(double noundef %105) #14, !tbaa !14
  %107 = tail call double @llvm.fabs.f64(double %35)
  %108 = fcmp ueq double %107, 0x7FF0000000000000
  %109 = add nuw i64 %92, 2
  %110 = icmp slt i64 %109, 1
  %111 = icmp samesign ugt i64 %109, %1
  %112 = select i1 %110, i1 true, i1 %111
  br i1 %108, label %115, label %113

113:                                              ; preds = %103
  br i1 %112, label %114, label %117

114:                                              ; preds = %113
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

115:                                              ; preds = %103
  br i1 %112, label %116, label %148

116:                                              ; preds = %115
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

117:                                              ; preds = %113
  %118 = getelementptr double, ptr %0, i64 %109
  %119 = getelementptr i8, ptr %118, i64 -8
  %120 = load double, ptr %119, align 8, !tbaa !12
  %121 = fsub double %35, %34
  %122 = fneg double %120
  %123 = tail call double @exp(double noundef %122) #14, !tbaa !14
  %124 = fadd double %123, 1.000000e+00
  %125 = fdiv double %121, %124
  %126 = add nuw nsw i64 %92, 2
  %127 = icmp samesign ugt i64 %126, %1
  br i1 %127, label %128, label %129

128:                                              ; preds = %117
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

129:                                              ; preds = %117
  %130 = fsub double %35, %34
  %131 = fcmp olt double %130, 0.000000e+00
  br i1 %131, label %132, label %133

132:                                              ; preds = %129
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

133:                                              ; preds = %129
  %134 = tail call double @log(double noundef %130) #14, !tbaa !14
  %135 = tail call noundef double @llvm.fabs.f64(double %120)
  %136 = fsub double %134, %135
  %137 = fneg double %135
  %138 = fcmp ogt double %135, 3.700000e+01
  %139 = tail call double @exp(double noundef %137) #14, !tbaa !14
  br i1 %138, label %144, label %140

140:                                              ; preds = %133
  %141 = fcmp olt double %139, -1.000000e+00
  br i1 %141, label %156, label %142

142:                                              ; preds = %140
  %143 = tail call double @log1p(double noundef %139) #14, !tbaa !14
  br label %144

144:                                              ; preds = %133, %142
  %145 = phi double [ %143, %142 ], [ %139, %133 ]
  %146 = fmul double %145, 2.000000e+00
  %147 = fsub double %136, %146
  br label %157

148:                                              ; preds = %115
  %149 = getelementptr double, ptr %0, i64 %109
  %150 = getelementptr i8, ptr %149, i64 -8
  %151 = load double, ptr %150, align 8, !tbaa !12
  %152 = tail call double @exp(double noundef %151) #14, !tbaa !14
  %153 = add nuw nsw i64 %92, 2
  %154 = icmp samesign ugt i64 %153, %1
  br i1 %154, label %155, label %157

155:                                              ; preds = %148
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

156:                                              ; preds = %140
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

157:                                              ; preds = %144, %148
  %158 = phi double [ %152, %148 ], [ %125, %144 ]
  %159 = phi double [ %151, %148 ], [ %147, %144 ]
  %160 = fadd double %34, %158
  %161 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %98, double noundef 0.000000e+00) #15
  %162 = extractvalue { ptr, i64 } %161, 0
  %163 = extractvalue { ptr, i64 } %161, 1
  %164 = load i32, ptr %45, align 8, !tbaa !5
  %165 = icmp eq i32 %164, 0
  br i1 %165, label %170, label %1771

166:                                              ; preds = %89
  %167 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %168 = load i32, ptr %45, align 8, !tbaa !5
  %169 = icmp eq i32 %168, 0
  br i1 %169, label %209, label %1771

170:                                              ; preds = %157
  %171 = icmp sgt i64 %98, 0
  %172 = getelementptr i8, ptr %162, i64 -8
  br i1 %171, label %173, label %203

173:                                              ; preds = %170, %178
  %174 = phi double [ %181, %178 ], [ 0.000000e+00, %170 ]
  %175 = phi i64 [ %184, %178 ], [ 1, %170 ]
  %176 = icmp sgt i64 %175, %163
  br i1 %176, label %177, label %178

177:                                              ; preds = %173
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

178:                                              ; preds = %173
  %179 = uitofp nneg i64 %175 to double
  %180 = getelementptr double, ptr %172, i64 %175
  store double %179, ptr %180, align 8, !tbaa !12
  %181 = fadd double %174, %179
  %182 = icmp ne i64 %175, %98
  %183 = zext i1 %182 to i64
  %184 = add nuw nsw i64 %175, %183
  br i1 %182, label %173, label %185, !llvm.loop !15

185:                                              ; preds = %178
  %186 = sitofp i64 %98 to double
  %187 = fdiv double %181, %186
  %188 = add nsw i64 %98, -1
  %189 = uitofp nneg i64 %188 to double
  br label %190

190:                                              ; preds = %185, %194
  %191 = phi i64 [ %202, %194 ], [ 1, %185 ]
  %192 = icmp sgt i64 %191, %163
  br i1 %192, label %193, label %194

193:                                              ; preds = %190
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

194:                                              ; preds = %190
  %195 = getelementptr double, ptr %172, i64 %191
  %196 = load double, ptr %195, align 8, !tbaa !12
  %197 = fsub double %196, %187
  %198 = fmul double %197, 2.000000e+00
  %199 = fdiv double %198, %189
  store double %199, ptr %195, align 8, !tbaa !12
  %200 = icmp ne i64 %191, %98
  %201 = zext i1 %200 to i64
  %202 = add nuw nsw i64 %191, %201
  br i1 %200, label %190, label %203, !llvm.loop !17

203:                                              ; preds = %194, %170
  %204 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %25, double noundef 0.000000e+00) #15
  %205 = extractvalue { ptr, i64 } %204, 0
  %206 = extractvalue { ptr, i64 } %204, 1
  %207 = load i32, ptr %45, align 8, !tbaa !5
  %208 = icmp eq i32 %207, 0
  br i1 %208, label %213, label %1771

209:                                              ; preds = %166
  %210 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %211 = load i32, ptr %45, align 8, !tbaa !5
  %212 = icmp eq i32 %211, 0
  br i1 %212, label %292, label %1771

213:                                              ; preds = %203
  %214 = add i64 %98, -1
  %215 = call i64 @llvm.smax.i64(i64 %214, i64 1)
  %216 = fmul double %160, 2.000000e+00
  %217 = uitofp nneg i64 %215 to double
  %218 = fdiv double %216, %217
  br i1 %38, label %219, label %253

219:                                              ; preds = %213
  %220 = fmul double %218, 0x40040D931FF62705
  %221 = fcmp olt double %220, 0.000000e+00
  br i1 %221, label %222, label %223

222:                                              ; preds = %219
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

223:                                              ; preds = %219
  %224 = call double @sqrt(double noundef %220) #14, !tbaa !14
  %225 = load i32, ptr %45, align 8, !tbaa !5
  %226 = icmp eq i32 %225, 0
  br i1 %226, label %227, label %1771

227:                                              ; preds = %223
  %228 = fmul double %106, %224
  %229 = fmul double %218, 0x400921FB54442D18
  %230 = fmul double %229, 5.000000e-01
  %231 = fdiv double %230, %26
  %232 = fmul double %231, %231
  %233 = fmul double %232, -2.500000e-01
  %234 = icmp slt i64 %25, 1
  %235 = getelementptr i8, ptr %205, i64 -8
  br i1 %234, label %285, label %236

236:                                              ; preds = %227, %247
  %237 = phi i64 [ %252, %247 ], [ 1, %227 ]
  %238 = uitofp nneg i64 %237 to double
  %239 = fmul double %233, %238
  %240 = fmul double %239, %238
  %241 = call double @exp(double noundef %240) #14, !tbaa !14
  %242 = load i32, ptr %45, align 8, !tbaa !5
  %243 = icmp eq i32 %242, 0
  br i1 %243, label %244, label %1771

244:                                              ; preds = %236
  %245 = icmp sgt i64 %237, %206
  br i1 %245, label %246, label %247

246:                                              ; preds = %244
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

247:                                              ; preds = %244
  %248 = fmul double %228, %241
  %249 = getelementptr double, ptr %235, i64 %237
  store double %248, ptr %249, align 8, !tbaa !12
  %250 = icmp ne i64 %237, %25
  %251 = zext i1 %250 to i64
  %252 = add nuw nsw i64 %237, %251
  br i1 %250, label %236, label %285, !llvm.loop !18

253:                                              ; preds = %213
  %254 = fdiv double 0x3FFBB67AE8584CAA, %218
  %255 = fcmp olt double %254, 0.000000e+00
  br i1 %255, label %256, label %257

256:                                              ; preds = %253
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

257:                                              ; preds = %253
  %258 = call double @pow(double noundef %254, double noundef 1.500000e+00) #14, !tbaa !14
  %259 = load i32, ptr %45, align 8, !tbaa !5
  %260 = icmp eq i32 %259, 0
  br i1 %260, label %261, label %1771

261:                                              ; preds = %257
  %262 = fmul double %106, 2.000000e+00
  %263 = fmul double %262, %258
  %264 = icmp slt i64 %25, 1
  %265 = getelementptr i8, ptr %205, i64 -8
  br i1 %264, label %285, label %266

266:                                              ; preds = %261
  %267 = fmul double %218, %218
  %268 = fdiv double 3.000000e+00, %267
  %269 = fmul double %26, 2.000000e+00
  %270 = fdiv double 0x400921FB54442D18, %269
  br label %271

271:                                              ; preds = %266, %275
  %272 = phi i64 [ %284, %275 ], [ 1, %266 ]
  %273 = icmp sgt i64 %272, %206
  br i1 %273, label %274, label %275

274:                                              ; preds = %271
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

275:                                              ; preds = %271
  %276 = uitofp nneg i64 %272 to double
  %277 = fmul double %270, %276
  %278 = fmul double %277, %277
  %279 = fadd double %268, %278
  %280 = fdiv double %263, %279
  %281 = getelementptr double, ptr %265, i64 %272
  store double %280, ptr %281, align 8, !tbaa !12
  %282 = icmp ne i64 %272, %25
  %283 = zext i1 %282 to i64
  %284 = add nuw nsw i64 %272, %283
  br i1 %282, label %271, label %285, !llvm.loop !19

285:                                              ; preds = %275, %247, %261, %227
  %286 = mul i64 %98, %25
  %287 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %286, double noundef 0.000000e+00) #15
  %288 = extractvalue { ptr, i64 } %287, 0
  %289 = extractvalue { ptr, i64 } %287, 1
  %290 = load i32, ptr %45, align 8, !tbaa !5
  %291 = icmp eq i32 %290, 0
  br i1 %291, label %296, label %1771

292:                                              ; preds = %209
  %293 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %294 = load i32, ptr %45, align 8, !tbaa !5
  %295 = icmp eq i32 %294, 0
  br i1 %295, label %356, label %1771

296:                                              ; preds = %285
  %297 = icmp sgt i64 %98, 0
  %298 = getelementptr i8, ptr %162, i64 -8
  br i1 %297, label %299, label %350

299:                                              ; preds = %296
  %300 = icmp sgt i64 %25, 0
  %301 = getelementptr i8, ptr %288, i64 -8
  %302 = fmul double %26, 2.000000e+00
  %303 = fdiv double 0x400921FB54442D18, %302
  %304 = fcmp olt double %26, 0.000000e+00
  br label %305

305:                                              ; preds = %346, %299
  %306 = phi i64 [ 1, %299 ], [ %349, %346 ]
  br i1 %300, label %307, label %346

307:                                              ; preds = %305
  %308 = icmp sgt i64 %306, %163
  %309 = getelementptr double, ptr %298, i64 %306
  %310 = add nsw i64 %306, -1
  %311 = mul i64 %310, %25
  br label %312

312:                                              ; preds = %340, %307
  %313 = phi i64 [ 1, %307 ], [ %345, %340 ]
  br i1 %308, label %314, label %315

314:                                              ; preds = %312
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

315:                                              ; preds = %312
  %316 = load double, ptr %309, align 8, !tbaa !12
  %317 = fadd double %26, %316
  %318 = fmul double %303, %317
  %319 = uitofp nneg i64 %313 to double
  %320 = fmul double %318, %319
  %321 = call double @llvm.fabs.f64(double %320)
  %322 = fcmp oeq double %321, 0x7FF0000000000000
  br i1 %322, label %323, label %324

323:                                              ; preds = %315
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

324:                                              ; preds = %315
  %325 = call double @sin(double noundef %320) #14, !tbaa !14
  %326 = load i32, ptr %45, align 8, !tbaa !5
  %327 = icmp eq i32 %326, 0
  br i1 %327, label %328, label %1771

328:                                              ; preds = %324
  br i1 %304, label %329, label %330

329:                                              ; preds = %328
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

330:                                              ; preds = %328
  %331 = call double @sqrt(double noundef %26) #14, !tbaa !14
  %332 = load i32, ptr %45, align 8, !tbaa !5
  %333 = icmp eq i32 %332, 0
  br i1 %333, label %334, label %1771

334:                                              ; preds = %330
  %335 = add i64 %313, %311
  %336 = icmp slt i64 %335, 1
  %337 = icmp sgt i64 %335, %289
  %338 = select i1 %336, i1 true, i1 %337
  br i1 %338, label %339, label %340

339:                                              ; preds = %334
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

340:                                              ; preds = %334
  %341 = fdiv double %325, %331
  %342 = getelementptr double, ptr %301, i64 %335
  store double %341, ptr %342, align 8, !tbaa !12
  %343 = icmp ne i64 %313, %25
  %344 = zext i1 %343 to i64
  %345 = add nuw nsw i64 %313, %344
  br i1 %343, label %312, label %346, !llvm.loop !20

346:                                              ; preds = %340, %305
  %347 = icmp ne i64 %306, %98
  %348 = zext i1 %347 to i64
  %349 = add nuw nsw i64 %306, %348
  br i1 %347, label %305, label %350, !llvm.loop !21

350:                                              ; preds = %346, %296
  %351 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %98, double noundef 0.000000e+00) #15
  %352 = extractvalue { ptr, i64 } %351, 0
  %353 = extractvalue { ptr, i64 } %351, 1
  %354 = load i32, ptr %45, align 8, !tbaa !5
  %355 = icmp eq i32 %354, 0
  br i1 %355, label %360, label %1771

356:                                              ; preds = %292
  %357 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %358 = load i32, ptr %45, align 8, !tbaa !5
  %359 = icmp eq i32 %358, 0
  br i1 %359, label %423, label %1771

360:                                              ; preds = %350
  %361 = getelementptr i8, ptr %352, i64 -8
  %362 = icmp sgt i64 %25, 0
  %363 = getelementptr i8, ptr %288, i64 -8
  %364 = getelementptr i8, ptr %205, i64 -8
  %365 = getelementptr i8, ptr %0, i64 -8
  %366 = add nuw i64 %92, 2
  br i1 %297, label %367, label %414

367:                                              ; preds = %360, %409
  %368 = phi i64 [ %413, %409 ], [ 1, %360 ]
  br i1 %362, label %369, label %405

369:                                              ; preds = %367
  %370 = add nsw i64 %368, -1
  %371 = mul i64 %370, %25
  %372 = load i32, ptr %45, align 8
  %373 = icmp eq i32 %372, 0
  br label %374

374:                                              ; preds = %369, %394
  %375 = phi double [ %401, %394 ], [ 0.000000e+00, %369 ]
  %376 = phi i64 [ %404, %394 ], [ 1, %369 ]
  %377 = add i64 %376, %371
  %378 = icmp slt i64 %377, 1
  %379 = icmp sgt i64 %377, %289
  %380 = select i1 %378, i1 true, i1 %379
  br i1 %380, label %381, label %382

381:                                              ; preds = %374
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

382:                                              ; preds = %374
  %383 = getelementptr double, ptr %363, i64 %377
  %384 = load double, ptr %383, align 8, !tbaa !12
  br i1 %373, label %385, label %1766

385:                                              ; preds = %382
  %386 = icmp sgt i64 %376, %206
  br i1 %386, label %387, label %388

387:                                              ; preds = %385
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

388:                                              ; preds = %385
  %389 = add i64 %366, %376
  %390 = icmp slt i64 %389, 1
  %391 = icmp sgt i64 %389, %1
  %392 = or i1 %390, %391
  br i1 %392, label %393, label %394

393:                                              ; preds = %388
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

394:                                              ; preds = %388
  %395 = getelementptr double, ptr %364, i64 %376
  %396 = load double, ptr %395, align 8, !tbaa !12
  %397 = fmul double %384, %396
  %398 = getelementptr double, ptr %365, i64 %389
  %399 = load double, ptr %398, align 8, !tbaa !12
  %400 = fmul double %397, %399
  %401 = fadd double %375, %400
  %402 = icmp ne i64 %376, %25
  %403 = zext i1 %402 to i64
  %404 = add nuw nsw i64 %376, %403
  br i1 %402, label %374, label %405, !llvm.loop !22

405:                                              ; preds = %394, %367
  %406 = phi double [ 0.000000e+00, %367 ], [ %401, %394 ]
  %407 = icmp sgt i64 %368, %353
  br i1 %407, label %408, label %409

408:                                              ; preds = %405
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

409:                                              ; preds = %405
  %410 = getelementptr double, ptr %361, i64 %368
  store double %406, ptr %410, align 8, !tbaa !12
  %411 = icmp ne i64 %368, %98
  %412 = zext i1 %411 to i64
  %413 = add nuw nsw i64 %368, %412
  br i1 %411, label %367, label %414, !llvm.loop !23

414:                                              ; preds = %409, %360
  %415 = load i32, ptr %45, align 8, !tbaa !5
  %416 = icmp eq i32 %415, 0
  br i1 %416, label %417, label %1771

417:                                              ; preds = %414
  %418 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %419 = extractvalue { ptr, i64 } %418, 0
  %420 = extractvalue { ptr, i64 } %418, 1
  %421 = load i32, ptr %45, align 8, !tbaa !5
  %422 = icmp eq i32 %421, 0
  br i1 %422, label %429, label %1771

423:                                              ; preds = %356
  %424 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %425 = extractvalue { ptr, i64 } %424, 0
  %426 = extractvalue { ptr, i64 } %424, 1
  %427 = load i32, ptr %45, align 8, !tbaa !5
  %428 = icmp eq i32 %427, 0
  br i1 %428, label %478, label %1771

429:                                              ; preds = %417
  %430 = getelementptr i8, ptr %352, i64 -8
  %431 = getelementptr i8, ptr %419, i64 -8
  br i1 %33, label %432, label %450

432:                                              ; preds = %429
  %433 = icmp slt i64 %8, 1
  br i1 %433, label %478, label %434

434:                                              ; preds = %432, %443
  %435 = phi i64 [ %449, %443 ], [ 1, %432 ]
  %436 = call i64 @llvm.smin.i64(i64 %98, i64 %435)
  %437 = icmp slt i64 %436, 1
  %438 = icmp sgt i64 %436, %353
  %439 = select i1 %437, i1 true, i1 %438
  %440 = icmp sgt i64 %435, %420
  %441 = select i1 %439, i1 true, i1 %440
  br i1 %441, label %442, label %443

442:                                              ; preds = %434
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

443:                                              ; preds = %434
  %444 = getelementptr double, ptr %430, i64 %436
  %445 = load double, ptr %444, align 8, !tbaa !12
  %446 = getelementptr double, ptr %431, i64 %435
  store double %445, ptr %446, align 8, !tbaa !12
  %447 = icmp ne i64 %435, %8
  %448 = zext i1 %447 to i64
  %449 = add nuw nsw i64 %435, %448
  br i1 %447, label %434, label %478, !llvm.loop !24

450:                                              ; preds = %429
  %451 = icmp slt i64 %8, 2
  br i1 %451, label %478, label %452

452:                                              ; preds = %450, %470
  %453 = phi double [ %467, %470 ], [ 0.000000e+00, %450 ]
  %454 = phi i64 [ %474, %470 ], [ 2, %450 ]
  %455 = add nsw i64 %454, -1
  %456 = icmp sgt i64 %455, %98
  br i1 %456, label %466, label %457

457:                                              ; preds = %452
  %458 = icmp samesign ult i64 %454, 2
  %459 = icmp sgt i64 %455, %353
  %460 = select i1 %458, i1 true, i1 %459
  br i1 %460, label %461, label %462

461:                                              ; preds = %457
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

462:                                              ; preds = %457
  %463 = getelementptr double, ptr %430, i64 %455
  %464 = load double, ptr %463, align 8, !tbaa !12
  %465 = fadd double %453, %464
  br label %466

466:                                              ; preds = %462, %452
  %467 = phi double [ %465, %462 ], [ %453, %452 ]
  %468 = icmp sgt i64 %454, %420
  br i1 %468, label %469, label %470

469:                                              ; preds = %466
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

470:                                              ; preds = %466
  %471 = getelementptr double, ptr %431, i64 %454
  store double %467, ptr %471, align 8, !tbaa !12
  %472 = icmp ne i64 %454, %8
  %473 = zext i1 %472 to i64
  %474 = add nuw nsw i64 %454, %473
  br i1 %472, label %452, label %475, !llvm.loop !25

475:                                              ; preds = %470
  %476 = load i32, ptr %45, align 8, !tbaa !5
  %477 = icmp eq i32 %476, 0
  br i1 %477, label %478, label %1771

478:                                              ; preds = %443, %450, %423, %432, %475
  %479 = phi double [ %159, %475 ], [ %159, %432 ], [ 0.000000e+00, %423 ], [ %159, %450 ], [ %159, %443 ]
  %480 = phi double [ %160, %475 ], [ %160, %432 ], [ 1.000000e+00, %423 ], [ %160, %450 ], [ %160, %443 ]
  %481 = phi double [ %106, %475 ], [ %106, %432 ], [ 0.000000e+00, %423 ], [ %106, %450 ], [ %106, %443 ]
  %482 = phi ptr [ %419, %475 ], [ %419, %432 ], [ %425, %423 ], [ %419, %450 ], [ %419, %443 ]
  %483 = phi i64 [ %420, %475 ], [ %420, %432 ], [ %426, %423 ], [ %420, %450 ], [ %420, %443 ]
  %484 = add i64 %17, 1
  %485 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %484, double noundef 0.000000e+00) #15
  %486 = extractvalue { ptr, i64 } %485, 0
  %487 = extractvalue { ptr, i64 } %485, 1
  %488 = load i32, ptr %45, align 8, !tbaa !5
  %489 = icmp eq i32 %488, 0
  br i1 %489, label %490, label %1771

490:                                              ; preds = %478
  %491 = icmp slt i64 %17, 1
  %492 = getelementptr i8, ptr %486, i64 -8
  %493 = getelementptr i8, ptr %0, i64 -8
  br i1 %491, label %543, label %494

494:                                              ; preds = %490, %509
  %495 = phi i64 [ %516, %509 ], [ 1, %490 ]
  %496 = icmp sgt i64 %495, %487
  br i1 %496, label %497, label %498

497:                                              ; preds = %494
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

498:                                              ; preds = %494
  %499 = getelementptr double, ptr %492, i64 %495
  %500 = load double, ptr %499, align 8, !tbaa !12
  %501 = add nuw i64 %495, 3
  %502 = icmp slt i64 %501, 1
  %503 = icmp sgt i64 %501, %1
  %504 = or i1 %502, %503
  br i1 %504, label %505, label %506

505:                                              ; preds = %498
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

506:                                              ; preds = %498
  %507 = icmp slt i64 %495, %487
  br i1 %507, label %509, label %508

508:                                              ; preds = %506
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

509:                                              ; preds = %506
  %510 = getelementptr double, ptr %493, i64 %501
  %511 = load double, ptr %510, align 8, !tbaa !12
  %512 = fadd double %500, %511
  %513 = getelementptr double, ptr %486, i64 %495
  store double %512, ptr %513, align 8, !tbaa !12
  %514 = icmp ne i64 %495, %17
  %515 = zext i1 %514 to i64
  %516 = add nuw nsw i64 %495, %515
  br i1 %514, label %494, label %517, !llvm.loop !26

517:                                              ; preds = %509
  %518 = icmp slt i64 %20, 1
  %519 = getelementptr i8, ptr %18, i64 -8
  br i1 %518, label %539, label %520

520:                                              ; preds = %517, %532
  %521 = phi double [ %535, %532 ], [ 0.000000e+00, %517 ]
  %522 = phi i64 [ %538, %532 ], [ 1, %517 ]
  %523 = icmp sgt i64 %522, %19
  br i1 %523, label %524, label %525

524:                                              ; preds = %520
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

525:                                              ; preds = %520
  %526 = getelementptr i64, ptr %519, i64 %522
  %527 = load i64, ptr %526, align 8, !tbaa !27
  %528 = icmp slt i64 %527, 1
  %529 = icmp sgt i64 %527, %487
  %530 = select i1 %528, i1 true, i1 %529
  br i1 %530, label %531, label %532

531:                                              ; preds = %525
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

532:                                              ; preds = %525
  %533 = getelementptr double, ptr %492, i64 %527
  %534 = load double, ptr %533, align 8, !tbaa !12
  %535 = fadd double %521, %534
  %536 = icmp ne i64 %522, %20
  %537 = zext i1 %536 to i64
  %538 = add nuw nsw i64 %522, %537
  br i1 %536, label %520, label %539, !llvm.loop !29

539:                                              ; preds = %532, %517
  %540 = phi double [ 0.000000e+00, %517 ], [ %535, %532 ]
  %541 = sitofp i64 %20 to double
  %542 = fdiv double %540, %541
  br label %543

543:                                              ; preds = %490, %539
  %544 = phi double [ %542, %539 ], [ 0.000000e+00, %490 ]
  br i1 %33, label %565, label %545

545:                                              ; preds = %543
  %546 = icmp slt i64 %20, 1
  %547 = getelementptr i8, ptr %482, i64 -8
  br i1 %546, label %560, label %548

548:                                              ; preds = %545, %553
  %549 = phi double [ %556, %553 ], [ 0.000000e+00, %545 ]
  %550 = phi i64 [ %559, %553 ], [ 1, %545 ]
  %551 = icmp sgt i64 %550, %483
  br i1 %551, label %552, label %553

552:                                              ; preds = %548
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

553:                                              ; preds = %548
  %554 = getelementptr double, ptr %547, i64 %550
  %555 = load double, ptr %554, align 8, !tbaa !12
  %556 = fadd double %549, %555
  %557 = icmp ne i64 %550, %20
  %558 = zext i1 %557 to i64
  %559 = add nuw nsw i64 %550, %558
  br i1 %557, label %548, label %560, !llvm.loop !30

560:                                              ; preds = %553, %545
  %561 = phi double [ 0.000000e+00, %545 ], [ %556, %553 ]
  %562 = sitofp i64 %20 to double
  %563 = fdiv double %561, %562
  %564 = fadd double %544, %563
  br label %565

565:                                              ; preds = %543, %560
  %566 = phi double [ %544, %543 ], [ %564, %560 ]
  %567 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %568 = extractvalue { ptr, i64 } %567, 0
  %569 = extractvalue { ptr, i64 } %567, 1
  %570 = load i32, ptr %45, align 8, !tbaa !5
  %571 = icmp eq i32 %570, 0
  br i1 %571, label %572, label %1771

572:                                              ; preds = %565
  %573 = icmp sgt i64 %8, 0
  %574 = getelementptr i8, ptr %18, i64 -8
  %575 = getelementptr i8, ptr %482, i64 -8
  %576 = getelementptr i8, ptr %568, i64 -8
  br i1 %573, label %577, label %610

577:                                              ; preds = %572
  %578 = icmp eq i64 %1, 0
  br i1 %578, label %584, label %579

579:                                              ; preds = %577, %601
  %580 = phi i64 [ %609, %601 ], [ 1, %577 ]
  %581 = load double, ptr %0, align 8, !tbaa !12
  %582 = fsub double %581, %566
  %583 = icmp sgt i64 %580, %19
  br i1 %583, label %585, label %586

584:                                              ; preds = %577
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

585:                                              ; preds = %579
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

586:                                              ; preds = %579
  %587 = getelementptr i64, ptr %574, i64 %580
  %588 = load i64, ptr %587, align 8, !tbaa !27
  %589 = icmp slt i64 %588, 1
  %590 = icmp sgt i64 %588, %487
  %591 = select i1 %589, i1 true, i1 %590
  br i1 %591, label %592, label %593

592:                                              ; preds = %586
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

593:                                              ; preds = %586
  %594 = getelementptr double, ptr %492, i64 %588
  %595 = load double, ptr %594, align 8, !tbaa !12
  %596 = icmp sgt i64 %580, %483
  br i1 %596, label %597, label %598

597:                                              ; preds = %593
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

598:                                              ; preds = %593
  %599 = icmp sgt i64 %580, %569
  br i1 %599, label %600, label %601

600:                                              ; preds = %598
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

601:                                              ; preds = %598
  %602 = fadd double %582, %595
  %603 = getelementptr double, ptr %575, i64 %580
  %604 = load double, ptr %603, align 8, !tbaa !12
  %605 = fadd double %602, %604
  %606 = getelementptr double, ptr %576, i64 %580
  store double %605, ptr %606, align 8, !tbaa !12
  %607 = icmp ne i64 %580, %8
  %608 = zext i1 %607 to i64
  %609 = add nuw nsw i64 %580, %608
  br i1 %607, label %579, label %610, !llvm.loop !31

610:                                              ; preds = %601, %572
  %611 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %612 = extractvalue { ptr, i64 } %611, 0
  %613 = extractvalue { ptr, i64 } %611, 1
  %614 = load i32, ptr %45, align 8, !tbaa !5
  %615 = icmp eq i32 %614, 0
  br i1 %615, label %616, label %1771

616:                                              ; preds = %610
  %617 = icmp sgt i64 %8, 0
  %618 = getelementptr i8, ptr %568, i64 -8
  %619 = getelementptr i8, ptr %612, i64 -8
  br i1 %617, label %620, label %638

620:                                              ; preds = %616, %633
  %621 = phi i64 [ %637, %633 ], [ 1, %616 ]
  %622 = icmp sgt i64 %621, %569
  br i1 %622, label %623, label %624

623:                                              ; preds = %620
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

624:                                              ; preds = %620
  %625 = getelementptr double, ptr %618, i64 %621
  %626 = load double, ptr %625, align 8, !tbaa !12
  %627 = call double @exp(double noundef %626) #14, !tbaa !14
  %628 = load i32, ptr %45, align 8, !tbaa !5
  %629 = icmp eq i32 %628, 0
  br i1 %629, label %630, label %1771

630:                                              ; preds = %624
  %631 = icmp sgt i64 %621, %613
  br i1 %631, label %632, label %633

632:                                              ; preds = %630
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

633:                                              ; preds = %630
  %634 = getelementptr double, ptr %619, i64 %621
  store double %627, ptr %634, align 8, !tbaa !12
  %635 = icmp ne i64 %621, %8
  %636 = zext i1 %635 to i64
  %637 = add nuw nsw i64 %621, %636
  br i1 %635, label %620, label %638, !llvm.loop !32

638:                                              ; preds = %633, %616
  %639 = icmp slt i64 %613, 1
  br i1 %639, label %640, label %641

640:                                              ; preds = %638
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

641:                                              ; preds = %638
  %642 = load double, ptr %612, align 8, !tbaa !12
  %643 = icmp sgt i64 %7, 1
  %644 = getelementptr i8, ptr %6, i64 -8
  br i1 %643, label %645, label %663

645:                                              ; preds = %641, %650
  %646 = phi double [ %653, %650 ], [ 0.000000e+00, %641 ]
  %647 = phi i64 [ %656, %650 ], [ 2, %641 ]
  %648 = icmp sgt i64 %647, %7
  br i1 %648, label %649, label %650

649:                                              ; preds = %645
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

650:                                              ; preds = %645
  %651 = getelementptr double, ptr %644, i64 %647
  %652 = load double, ptr %651, align 8, !tbaa !12
  %653 = fadd double %646, %652
  %654 = icmp ne i64 %647, %7
  %655 = zext i1 %654 to i64
  %656 = add nuw nsw i64 %647, %655
  br i1 %654, label %645, label %657, !llvm.loop !33

657:                                              ; preds = %650
  %658 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %7, double noundef 0.000000e+00) #15
  %659 = extractvalue { ptr, i64 } %658, 0
  %660 = extractvalue { ptr, i64 } %658, 1
  %661 = load i32, ptr %45, align 8, !tbaa !5
  %662 = icmp eq i32 %661, 0
  br i1 %662, label %669, label %1771

663:                                              ; preds = %641
  %664 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %7, double noundef 0.000000e+00) #15
  %665 = extractvalue { ptr, i64 } %664, 0
  %666 = extractvalue { ptr, i64 } %664, 1
  %667 = load i32, ptr %45, align 8, !tbaa !5
  %668 = icmp eq i32 %667, 0
  br i1 %668, label %688, label %1771

669:                                              ; preds = %657, %680
  %670 = phi i64 [ %687, %680 ], [ 2, %657 ]
  %671 = icmp sgt i64 %670, %7
  br i1 %671, label %672, label %673

672:                                              ; preds = %669
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

673:                                              ; preds = %669
  %674 = sub nsw i64 %7, %670
  %675 = add nuw i64 %674, 1
  %676 = icmp ugt i64 %674, 9223372036854775806
  %677 = icmp sgt i64 %675, %660
  %678 = select i1 %676, i1 true, i1 %677
  br i1 %678, label %679, label %680

679:                                              ; preds = %673
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

680:                                              ; preds = %673
  %681 = getelementptr double, ptr %644, i64 %670
  %682 = load double, ptr %681, align 8, !tbaa !12
  %683 = fdiv double %682, %653
  %684 = getelementptr double, ptr %659, i64 %674
  store double %683, ptr %684, align 8, !tbaa !12
  %685 = icmp ne i64 %670, %7
  %686 = zext i1 %685 to i64
  %687 = add nuw nsw i64 %670, %686
  br i1 %685, label %669, label %688, !llvm.loop !34

688:                                              ; preds = %680, %663
  %689 = phi ptr [ %665, %663 ], [ %659, %680 ]
  %690 = phi i64 [ %666, %663 ], [ %660, %680 ]
  %691 = add i64 %690, -1
  %692 = getelementptr i8, ptr %689, i64 -8
  %693 = icmp sgt i64 %691, -1
  br i1 %693, label %694, label %711

694:                                              ; preds = %688, %702
  %695 = phi double [ %707, %702 ], [ 0.000000e+00, %688 ]
  %696 = phi i64 [ %710, %702 ], [ 0, %688 ]
  %697 = sub i64 %690, %696
  %698 = icmp slt i64 %697, 1
  %699 = icmp sgt i64 %697, %690
  %700 = or i1 %698, %699
  br i1 %700, label %701, label %702

701:                                              ; preds = %694
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

702:                                              ; preds = %694
  %703 = getelementptr double, ptr %692, i64 %697
  %704 = load double, ptr %703, align 8, !tbaa !12
  %705 = uitofp nneg i64 %696 to double
  %706 = fmul double %704, %705
  %707 = fadd double %695, %706
  %708 = icmp ne i64 %696, %691
  %709 = zext i1 %708 to i64
  %710 = add nuw nsw i64 %696, %709
  br i1 %708, label %694, label %711, !llvm.loop !35

711:                                              ; preds = %702, %688
  %712 = phi double [ 0.000000e+00, %688 ], [ %707, %702 ]
  %713 = fadd double %642, -1.000000e+00
  %714 = fmul double %642, %712
  %715 = fdiv double %713, %714
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %43) #13
  store double %715, ptr %43, align 8, !tbaa !12
  %716 = getelementptr inbounds nuw i8, ptr %43, i64 8
  store double -1.000000e+00, ptr %716, align 8, !tbaa !12
  %717 = call noundef double @_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E(ptr nonnull %43, i64 2) #15
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %43) #13
  %718 = load i32, ptr %45, align 8, !tbaa !5
  %719 = icmp eq i32 %718, 0
  br i1 %719, label %720, label %1771

720:                                              ; preds = %711
  %721 = fadd double %14, 1.000000e+00
  %722 = icmp sgt i64 %15, 0
  %723 = call double @llvm.fabs.f64(double %721)
  %724 = fcmp ogt double %723, %14
  %725 = and i1 %722, %724
  br i1 %725, label %726, label %771

726:                                              ; preds = %720
  %727 = fneg double %642
  br label %741

728:                                              ; preds = %763, %741
  %729 = phi double [ 0.000000e+00, %741 ], [ %766, %763 ]
  %730 = phi double [ 0.000000e+00, %741 ], [ %767, %763 ]
  %731 = fmul double %642, %730
  %732 = fadd double %731, -1.000000e+00
  %733 = fmul double %729, %727
  %734 = fdiv double %732, %733
  %735 = fsub double %742, %734
  %736 = add nuw nsw i64 %743, 1
  %737 = icmp slt i64 %736, %15
  %738 = call double @llvm.fabs.f64(double %734)
  %739 = fcmp ogt double %738, %14
  %740 = select i1 %737, i1 %739, i1 false
  br i1 %740, label %741, label %771

741:                                              ; preds = %726, %728
  %742 = phi double [ %717, %726 ], [ %735, %728 ]
  %743 = phi i64 [ 0, %726 ], [ %736, %728 ]
  br i1 %693, label %744, label %728

744:                                              ; preds = %741
  %745 = fneg double %742
  br label %746

746:                                              ; preds = %763, %744
  %747 = phi double [ 0.000000e+00, %744 ], [ %767, %763 ]
  %748 = phi double [ 0.000000e+00, %744 ], [ %766, %763 ]
  %749 = phi i64 [ 0, %744 ], [ %770, %763 ]
  %750 = sub i64 %690, %749
  %751 = icmp slt i64 %750, 1
  %752 = icmp sgt i64 %750, %690
  %753 = or i1 %751, %752
  br i1 %753, label %754, label %755

754:                                              ; preds = %746
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

755:                                              ; preds = %746
  %756 = getelementptr double, ptr %692, i64 %750
  %757 = load double, ptr %756, align 8, !tbaa !12
  %758 = uitofp nneg i64 %749 to double
  %759 = fmul double %745, %758
  %760 = call double @exp(double noundef %759) #14, !tbaa !14
  %761 = load i32, ptr %45, align 8, !tbaa !5
  %762 = icmp eq i32 %761, 0
  br i1 %762, label %763, label %1771

763:                                              ; preds = %755
  %764 = fmul double %757, %760
  %765 = fmul double %764, %758
  %766 = fadd double %748, %765
  %767 = fadd double %747, %764
  %768 = icmp ne i64 %749, %691
  %769 = zext i1 %768 to i64
  %770 = add nuw nsw i64 %749, %769
  br i1 %768, label %746, label %728, !llvm.loop !36

771:                                              ; preds = %728, %720
  %772 = phi double [ %717, %720 ], [ %735, %728 ]
  %773 = call i64 @llvm.smin.i64(i64 %13, i64 %3)
  %774 = icmp slt i64 %773, 1
  %775 = getelementptr i8, ptr %2, i64 -8
  br i1 %774, label %789, label %776

776:                                              ; preds = %771, %781
  %777 = phi i64 [ %788, %781 ], [ 1, %771 ]
  %778 = phi double [ %785, %781 ], [ 0.000000e+00, %771 ]
  %779 = icmp sgt i64 %777, %3
  br i1 %779, label %780, label %781

780:                                              ; preds = %776
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1771

781:                                              ; preds = %776
  %782 = getelementptr i64, ptr %775, i64 %777
  %783 = load i64, ptr %782, align 8, !tbaa !27
  %784 = sitofp i64 %783 to double
  %785 = fadd double %778, %784
  %786 = icmp ne i64 %777, %773
  %787 = zext i1 %786 to i64
  %788 = add nuw nsw i64 %777, %787
  br i1 %786, label %776, label %789, !llvm.loop !37

789:                                              ; preds = %781, %771
  %790 = phi double [ 0.000000e+00, %771 ], [ %785, %781 ]
  %791 = icmp eq i64 %773, 0
  br i1 %791, label %806, label %792

792:                                              ; preds = %789
  %793 = sitofp i64 %773 to double
  %794 = fdiv double %790, %793
  %795 = fcmp olt double %794, 0.000000e+00
  br i1 %795, label %796, label %797

796:                                              ; preds = %792
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1771

797:                                              ; preds = %792
  %798 = call double @log(double noundef %794) #14, !tbaa !14
  %799 = load i32, ptr %45, align 8, !tbaa !5
  %800 = icmp eq i32 %799, 0
  br i1 %800, label %801, label %1771

801:                                              ; preds = %797
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %41) #13
  store double 0.000000e+00, ptr %41, align 8, !tbaa !12
  %802 = getelementptr inbounds nuw i8, ptr %41, i64 8
  store double %798, ptr %802, align 8, !tbaa !12
  %803 = call noundef double @_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E(ptr nonnull %41, i64 2) #15
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %41) #13
  %804 = load i32, ptr %45, align 8, !tbaa !5
  %805 = icmp eq i32 %804, 0
  br i1 %805, label %806, label %1771

806:                                              ; preds = %789, %801
  %807 = phi double [ %803, %801 ], [ 0.000000e+00, %789 ]
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %44) #13
  %808 = add i64 %9, %8
  store i64 2, ptr %44, align 8
  %809 = getelementptr inbounds nuw i8, ptr %44, i64 8
  store i64 %808, ptr %809, align 8
  %810 = icmp slt i64 %1, 2
  br i1 %810, label %811, label %812

811:                                              ; preds = %806
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

812:                                              ; preds = %806
  %813 = getelementptr i8, ptr %0, i64 8
  %814 = load double, ptr %813, align 8, !tbaa !12
  %815 = sitofp i64 %9 to double
  %816 = fmul double %772, %815
  %817 = fsub double %814, %816
  %818 = call double @exp(double noundef %817) #14, !tbaa !14
  %819 = load i32, ptr %45, align 8, !tbaa !5
  %820 = icmp eq i32 %819, 0
  br i1 %820, label %821, label %1764

821:                                              ; preds = %812
  call void @llvm.lifetime.start.p0(i64 8, ptr nonnull %42) #13
  store double %818, ptr %42, align 8, !tbaa !12
  %822 = call { ptr, i64 } @_ZN6rk_cpp12array_valuesIdEENS_5arrayIT_EERNS_7contextESt16initializer_listIS2_E(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr nonnull %42, i64 1) #15
  %823 = extractvalue { ptr, i64 } %822, 0
  %824 = extractvalue { ptr, i64 } %822, 1
  call void @llvm.lifetime.end.p0(i64 8, ptr nonnull %42) #13
  %825 = load i32, ptr %45, align 8, !tbaa !5
  %826 = icmp eq i32 %825, 0
  br i1 %826, label %827, label %1764

827:                                              ; preds = %821
  %828 = load i64, ptr %809, align 8, !tbaa !38
  %829 = load i64, ptr %44, align 8, !tbaa !40
  %830 = icmp slt i64 %828, %829
  br i1 %830, label %837, label %831

831:                                              ; preds = %827
  %832 = sub i64 %828, %829
  %833 = icmp ugt i64 %832, 9223372036854775806
  br i1 %833, label %834, label %835

834:                                              ; preds = %831
  store i32 8, ptr %45, align 8, !tbaa !5
  br label %1764

835:                                              ; preds = %831
  %836 = add nuw nsw i64 %832, 1
  br label %837

837:                                              ; preds = %835, %827
  %838 = phi i64 [ %836, %835 ], [ 0, %827 ]
  %839 = or i64 %838, %824
  %840 = icmp slt i64 %839, 0
  %841 = sub nuw nsw i64 9223372036854775807, %824
  %842 = icmp samesign ugt i64 %838, %841
  %843 = select i1 %840, i1 true, i1 %842
  br i1 %843, label %844, label %845

844:                                              ; preds = %837
  store i32 8, ptr %45, align 8, !tbaa !5
  br label %847

845:                                              ; preds = %837
  %846 = add nuw nsw i64 %838, %824
  br label %847

847:                                              ; preds = %844, %845
  %848 = phi i64 [ 0, %844 ], [ %846, %845 ]
  %849 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %848, double noundef 0.000000e+00) #15
  %850 = extractvalue { ptr, i64 } %849, 1
  %851 = load i32, ptr %45, align 8, !tbaa !5
  %852 = icmp eq i32 %851, 0
  br i1 %852, label %853, label %1764

853:                                              ; preds = %847
  %854 = extractvalue { ptr, i64 } %849, 0
  %855 = getelementptr i8, ptr %823, i64 -8
  %856 = getelementptr i8, ptr %854, i64 -8
  %857 = icmp slt i64 %824, 1
  br i1 %857, label %871, label %858

858:                                              ; preds = %853
  %859 = call i64 @llvm.smax.i64(i64 %850, i64 0)
  %860 = add nuw i64 %859, 1
  br label %867

861:                                              ; preds = %867
  %862 = getelementptr double, ptr %855, i64 %868
  %863 = load double, ptr %862, align 8, !tbaa !12
  %864 = getelementptr double, ptr %856, i64 %868
  store double %863, ptr %864, align 8, !tbaa !12
  %865 = add nuw i64 %868, 1
  %866 = icmp eq i64 %868, %824
  br i1 %866, label %871, label %867, !llvm.loop !41

867:                                              ; preds = %858, %861
  %868 = phi i64 [ %865, %861 ], [ 1, %858 ]
  %869 = icmp eq i64 %868, %860
  br i1 %869, label %870, label %861

870:                                              ; preds = %867
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

871:                                              ; preds = %861, %853
  %872 = icmp slt i64 %838, 1
  br i1 %872, label %955, label %873

873:                                              ; preds = %871
  %874 = icmp slt i64 %850, 0
  br label %879

875:                                              ; preds = %948
  %876 = getelementptr double, ptr %856, i64 %950
  store double %949, ptr %876, align 8, !tbaa !12
  %877 = add nuw i64 %880, 1
  %878 = icmp eq i64 %880, %838
  br i1 %878, label %955, label %879, !llvm.loop !43

879:                                              ; preds = %875, %873
  %880 = phi i64 [ 1, %873 ], [ %877, %875 ]
  %881 = call noundef i64 @_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr noundef nonnull align 8 dereferenceable(16) %44, i64 noundef %880) #15, !noalias !44
  %882 = load i32, ptr %45, align 8, !tbaa !5
  %883 = icmp eq i32 %882, 0
  br i1 %883, label %884, label %1764

884:                                              ; preds = %879
  %885 = icmp sgt i64 %881, %9
  %886 = call noundef i64 @_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr noundef nonnull align 8 dereferenceable(16) %44, i64 noundef %880) #15, !noalias !44
  %887 = load i32, ptr %45, align 8, !tbaa !5
  %888 = icmp eq i32 %887, 0
  br i1 %885, label %898, label %889

889:                                              ; preds = %884
  br i1 %888, label %890, label %1764

890:                                              ; preds = %889
  br i1 %874, label %891, label %892

891:                                              ; preds = %890
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !44
  br label %1764

892:                                              ; preds = %890
  %893 = add i64 %886, -1
  %894 = icmp slt i64 %893, 1
  %895 = icmp samesign ugt i64 %893, %850
  %896 = select i1 %894, i1 true, i1 %895
  br i1 %896, label %897, label %939

897:                                              ; preds = %892
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !44
  br label %1764

898:                                              ; preds = %884
  br i1 %888, label %899, label %1764

899:                                              ; preds = %898
  br i1 %874, label %900, label %901

900:                                              ; preds = %899
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !44
  br label %1764

901:                                              ; preds = %899
  %902 = sub i64 %886, %9
  %903 = icmp slt i64 %902, 1
  %904 = icmp sgt i64 %902, %613
  %905 = select i1 %903, i1 true, i1 %904
  br i1 %905, label %906, label %907

906:                                              ; preds = %901
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !44
  br label %1764

907:                                              ; preds = %901
  %908 = getelementptr double, ptr %619, i64 %902
  %909 = load double, ptr %908, align 8, !tbaa !12, !noalias !44
  %910 = add i64 %886, -1
  %911 = call i64 @llvm.smin.i64(i64 %910, i64 %691)
  %912 = icmp slt i64 %911, 1
  br i1 %912, label %936, label %913

913:                                              ; preds = %907, %925
  %914 = phi double [ %931, %925 ], [ 0.000000e+00, %907 ]
  %915 = phi i64 [ %934, %925 ], [ 1, %907 ]
  %916 = sub i64 %886, %915
  %917 = icmp slt i64 %916, 1
  %918 = icmp sgt i64 %916, %850
  %919 = select i1 %917, i1 true, i1 %918
  br i1 %919, label %935, label %920

920:                                              ; preds = %913
  %921 = sub i64 %690, %915
  %922 = icmp slt i64 %921, 1
  %923 = icmp sgt i64 %921, %690
  %924 = or i1 %922, %923
  br i1 %924, label %935, label %925

925:                                              ; preds = %920
  %926 = getelementptr double, ptr %856, i64 %916
  %927 = load double, ptr %926, align 8, !tbaa !12, !noalias !44
  %928 = getelementptr double, ptr %692, i64 %921
  %929 = load double, ptr %928, align 8, !tbaa !12, !noalias !44
  %930 = fmul double %927, %929
  %931 = fadd double %914, %930
  %932 = icmp ne i64 %915, %911
  %933 = zext i1 %932 to i64
  %934 = add nuw nsw i64 %915, %933
  br i1 %932, label %913, label %936, !llvm.loop !47

935:                                              ; preds = %920, %913
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !44
  br label %1764

936:                                              ; preds = %925, %907
  %937 = phi double [ 0.000000e+00, %907 ], [ %931, %925 ]
  %938 = fmul double %909, %937
  br label %948

939:                                              ; preds = %892
  %940 = getelementptr double, ptr %856, i64 %893
  %941 = load double, ptr %940, align 8, !tbaa !12, !noalias !44
  %942 = call double @exp(double noundef %772) #14, !tbaa !14, !noalias !44
  %943 = load i32, ptr %45, align 8, !tbaa !5, !noalias !44
  %944 = icmp eq i32 %943, 0
  %945 = fmul double %941, %942
  %946 = select i1 %944, double %945, double 0.000000e+00
  %947 = icmp eq i32 %943, 0
  br i1 %947, label %948, label %1764

948:                                              ; preds = %936, %939
  %949 = phi double [ %938, %936 ], [ %946, %939 ]
  %950 = add nsw i64 %880, %824
  %951 = icmp slt i64 %950, 1
  %952 = icmp sgt i64 %950, %850
  %953 = select i1 %951, i1 true, i1 %952
  br i1 %953, label %954, label %875

954:                                              ; preds = %948
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

955:                                              ; preds = %875, %871
  %956 = load i32, ptr %45, align 8, !tbaa !5
  %957 = icmp eq i32 %956, 0
  br i1 %957, label %958, label %1764

958:                                              ; preds = %955
  %959 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %22, double noundef 0.000000e+00) #15
  %960 = extractvalue { ptr, i64 } %959, 0
  %961 = extractvalue { ptr, i64 } %959, 1
  %962 = load i32, ptr %45, align 8, !tbaa !5
  %963 = icmp eq i32 %962, 0
  br i1 %963, label %964, label %1764

964:                                              ; preds = %958
  %965 = icmp eq i64 %22, 0
  %966 = getelementptr i8, ptr %21, i64 -8
  br i1 %965, label %988, label %967

967:                                              ; preds = %964, %978
  %968 = phi i64 [ %984, %978 ], [ 1, %964 ]
  %969 = sub nsw i64 %22, %968
  %970 = icmp sgt i64 %968, %22
  br i1 %970, label %971, label %972

971:                                              ; preds = %967
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

972:                                              ; preds = %967
  %973 = add nuw i64 %969, 1
  %974 = icmp ugt i64 %969, 9223372036854775806
  %975 = icmp sgt i64 %973, %961
  %976 = select i1 %974, i1 true, i1 %975
  br i1 %976, label %977, label %978

977:                                              ; preds = %972
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

978:                                              ; preds = %972
  %979 = getelementptr double, ptr %966, i64 %968
  %980 = load double, ptr %979, align 8, !tbaa !12
  %981 = getelementptr double, ptr %960, i64 %969
  store double %980, ptr %981, align 8, !tbaa !12
  %982 = icmp ne i64 %968, %22
  %983 = zext i1 %982 to i64
  %984 = add nuw nsw i64 %968, %983
  br i1 %982, label %967, label %985, !llvm.loop !48

985:                                              ; preds = %978
  %986 = load i32, ptr %45, align 8, !tbaa !5
  %987 = icmp eq i32 %986, 0
  br i1 %987, label %988, label %1764

988:                                              ; preds = %964, %985
  %989 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %990 = extractvalue { ptr, i64 } %989, 1
  %991 = load i32, ptr %45, align 8, !tbaa !5
  %992 = icmp eq i32 %991, 0
  br i1 %992, label %993, label %1764

993:                                              ; preds = %988
  %994 = extractvalue { ptr, i64 } %989, 0
  %995 = getelementptr i8, ptr %994, i64 -8
  %996 = icmp eq i64 %961, 0
  %997 = add i64 %961, -1
  %998 = getelementptr i8, ptr %960, i64 -8
  br i1 %617, label %999, label %1054

999:                                              ; preds = %993, %1048
  %1000 = phi i64 [ %1053, %1048 ], [ 1, %993 ]
  %1001 = add i64 %1000, %9
  br i1 %996, label %1002, label %1012

1002:                                             ; preds = %999
  %1003 = icmp slt i64 %1001, 1
  %1004 = icmp sgt i64 %1001, %850
  %1005 = select i1 %1003, i1 true, i1 %1004
  br i1 %1005, label %1006, label %1007

1006:                                             ; preds = %1002
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1007:                                             ; preds = %1002
  %1008 = getelementptr double, ptr %856, i64 %1001
  %1009 = load double, ptr %1008, align 8, !tbaa !12
  %1010 = icmp sgt i64 %1000, %990
  br i1 %1010, label %1011, label %1048

1011:                                             ; preds = %1007
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1012:                                             ; preds = %999
  %1013 = add i64 %1001, -1
  %1014 = call i64 @llvm.smin.i64(i64 %1013, i64 %997)
  %1015 = icmp sgt i64 %1014, -1
  br i1 %1015, label %1016, label %1044

1016:                                             ; preds = %1012
  %1017 = load i32, ptr %45, align 8
  %1018 = icmp eq i32 %1017, 0
  br label %1019

1019:                                             ; preds = %1016, %1036
  %1020 = phi double [ %1040, %1036 ], [ 0.000000e+00, %1016 ]
  %1021 = phi i64 [ %1043, %1036 ], [ 0, %1016 ]
  %1022 = sub i64 %1001, %1021
  %1023 = icmp slt i64 %1022, 1
  %1024 = icmp sgt i64 %1022, %850
  %1025 = select i1 %1023, i1 true, i1 %1024
  br i1 %1025, label %1026, label %1027

1026:                                             ; preds = %1019
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1027:                                             ; preds = %1019
  %1028 = getelementptr double, ptr %856, i64 %1022
  %1029 = load double, ptr %1028, align 8, !tbaa !12
  br i1 %1018, label %1030, label %1764

1030:                                             ; preds = %1027
  %1031 = sub i64 %961, %1021
  %1032 = icmp slt i64 %1031, 1
  %1033 = icmp sgt i64 %1031, %961
  %1034 = or i1 %1032, %1033
  br i1 %1034, label %1035, label %1036

1035:                                             ; preds = %1030
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1036:                                             ; preds = %1030
  %1037 = getelementptr double, ptr %998, i64 %1031
  %1038 = load double, ptr %1037, align 8, !tbaa !12
  %1039 = fmul double %1029, %1038
  %1040 = fadd double %1020, %1039
  %1041 = icmp ne i64 %1021, %1014
  %1042 = zext i1 %1041 to i64
  %1043 = add nuw nsw i64 %1021, %1042
  br i1 %1041, label %1019, label %1044, !llvm.loop !49

1044:                                             ; preds = %1036, %1012
  %1045 = phi double [ 0.000000e+00, %1012 ], [ %1040, %1036 ]
  %1046 = icmp sgt i64 %1000, %990
  br i1 %1046, label %1047, label %1048

1047:                                             ; preds = %1044
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1048:                                             ; preds = %1044, %1007
  %1049 = phi double [ %1009, %1007 ], [ %1045, %1044 ]
  %1050 = getelementptr double, ptr %995, i64 %1000
  store double %1049, ptr %1050, align 8, !tbaa !12
  %1051 = icmp ne i64 %1000, %8
  %1052 = zext i1 %1051 to i64
  %1053 = add nuw nsw i64 %1000, %1052
  br i1 %1051, label %999, label %1054, !llvm.loop !50

1054:                                             ; preds = %1048, %993
  %1055 = load i32, ptr %45, align 8, !tbaa !5
  %1056 = icmp eq i32 %1055, 0
  br i1 %1056, label %1057, label %1764

1057:                                             ; preds = %1054
  %1058 = icmp slt i64 %569, 1
  br i1 %1058, label %1059, label %1060

1059:                                             ; preds = %1057
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1060:                                             ; preds = %1057
  %1061 = load double, ptr %568, align 8, !tbaa !12
  %1062 = fcmp olt double %11, 0.000000e+00
  br i1 %1062, label %1063, label %1064

1063:                                             ; preds = %1060
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1064:                                             ; preds = %1060
  %1065 = call double @log(double noundef %11) #14, !tbaa !14
  %1066 = load i32, ptr %45, align 8, !tbaa !5
  %1067 = icmp eq i32 %1066, 0
  br i1 %1067, label %1068, label %1764

1068:                                             ; preds = %1064
  %1069 = fsub double %1061, %10
  %1070 = fcmp oeq double %11, 0.000000e+00
  %1071 = fcmp oeq double %1061, %10
  %1072 = select i1 %1070, i1 %1071, i1 false
  %1073 = select i1 %1072, double 1.000000e+00, double %11
  %1074 = fdiv double %1069, %1073
  %1075 = fmul double %1074, %1074
  %1076 = fmul double %1075, 5.000000e-01
  %1077 = fsub double 0xBFED67F1C864BEB4, %1076
  %1078 = fcmp une double %1061, %10
  %1079 = select i1 %1070, i1 %1078, i1 false
  %1080 = select i1 %1079, double 0.000000e+00, double %1065
  %1081 = fsub double %1077, %1080
  %1082 = fsub double %1081, %1061
  %1083 = load double, ptr %0, align 8, !tbaa !12
  %1084 = fsub double %1061, %1083
  br i1 %90, label %1085, label %1088

1085:                                             ; preds = %1068
  %1086 = icmp eq i64 %1, 2
  br i1 %1086, label %1087, label %1090

1087:                                             ; preds = %1085
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1088:                                             ; preds = %1068
  %1089 = fadd double %1083, 0.000000e+00
  br label %1153

1090:                                             ; preds = %1085
  %1091 = getelementptr i8, ptr %0, i64 16
  %1092 = load double, ptr %1091, align 8, !tbaa !12
  %1093 = fadd double %1083, %1092
  %1094 = call double @exp(double noundef %1092) #14, !tbaa !14
  %1095 = load i32, ptr %45, align 8, !tbaa !5
  %1096 = icmp eq i32 %1095, 0
  br i1 %1096, label %1097, label %1764

1097:                                             ; preds = %1090
  %1098 = fcmp olt double %23, 0.000000e+00
  br i1 %1098, label %1099, label %1100

1099:                                             ; preds = %1097
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1100:                                             ; preds = %1097
  %1101 = call double @log(double noundef %23) #14, !tbaa !14
  %1102 = load i32, ptr %45, align 8, !tbaa !5
  %1103 = icmp eq i32 %1102, 0
  br i1 %1103, label %1104, label %1764

1104:                                             ; preds = %1100
  %1105 = fcmp oeq double %23, 0.000000e+00
  %1106 = fcmp oeq double %1094, 0.000000e+00
  %1107 = select i1 %1105, i1 %1106, i1 false
  %1108 = select i1 %1107, double 1.000000e+00, double %23
  %1109 = fdiv double %1094, %1108
  %1110 = fmul double %1109, %1109
  %1111 = fmul double %1110, 5.000000e-01
  %1112 = fsub double 0xBFED67F1C864BEB4, %1111
  %1113 = fcmp une double %1094, 0.000000e+00
  %1114 = select i1 %1105, i1 %1113, i1 false
  %1115 = select i1 %1114, double 0.000000e+00, double %1101
  %1116 = fsub double %1112, %1115
  %1117 = fcmp olt double %1094, 0.000000e+00
  %1118 = fcmp oeq double %1094, 0.000000e+00
  br label %1119

1119:                                             ; preds = %1139, %1104
  %1120 = phi double [ %1116, %1104 ], [ %1149, %1139 ]
  %1121 = phi i64 [ 1, %1104 ], [ %1152, %1139 ]
  %1122 = add nuw i64 %1121, 3
  %1123 = icmp slt i64 %1122, 1
  %1124 = icmp sgt i64 %1122, %1
  %1125 = or i1 %1123, %1124
  br i1 %1125, label %1126, label %1127

1126:                                             ; preds = %1119
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1127:                                             ; preds = %1119
  %1128 = getelementptr double, ptr %493, i64 %1122
  %1129 = load double, ptr %1128, align 8, !tbaa !12
  br i1 %1117, label %1130, label %1131

1130:                                             ; preds = %1127
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1131:                                             ; preds = %1127
  %1132 = call double @log(double noundef %1094) #14, !tbaa !14
  %1133 = load i32, ptr %45, align 8, !tbaa !5
  %1134 = icmp eq i32 %1133, 0
  br i1 %1134, label %1135, label %1764

1135:                                             ; preds = %1131
  br i1 %1118, label %1136, label %1139

1136:                                             ; preds = %1135
  %1137 = fcmp oeq double %1129, 0.000000e+00
  br i1 %1137, label %1139, label %1138

1138:                                             ; preds = %1136
  br label %1139

1139:                                             ; preds = %1135, %1136, %1138
  %1140 = phi double [ 1.000000e+00, %1136 ], [ %1094, %1135 ], [ %1094, %1138 ]
  %1141 = fdiv double %1129, %1140
  %1142 = fmul double %1141, %1141
  %1143 = fmul double %1142, 5.000000e-01
  %1144 = fsub double 0xBFED67F1C864BEB4, %1143
  %1145 = fcmp une double %1129, 0.000000e+00
  %1146 = select i1 %1118, i1 %1145, i1 false
  %1147 = select i1 %1146, double 0.000000e+00, double %1132
  %1148 = fsub double %1144, %1147
  %1149 = fadd double %1120, %1148
  %1150 = icmp ne i64 %1121, %17
  %1151 = zext i1 %1150 to i64
  %1152 = add nuw nsw i64 %1121, %1151
  br i1 %1150, label %1119, label %1153, !llvm.loop !51

1153:                                             ; preds = %1139, %1088
  %1154 = phi double [ %1089, %1088 ], [ %1093, %1139 ]
  %1155 = phi double [ 0.000000e+00, %1088 ], [ %1149, %1139 ]
  br i1 %24, label %1156, label %1248

1156:                                             ; preds = %1153
  %1157 = add i64 %92, 1
  %1158 = icmp ugt i64 %92, 9223372036854775806
  %1159 = icmp sgt i64 %1157, %1
  %1160 = or i1 %1158, %1159
  br i1 %1160, label %1161, label %1162

1161:                                             ; preds = %1156
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1162:                                             ; preds = %1156
  %1163 = getelementptr double, ptr %0, i64 %1157
  %1164 = getelementptr i8, ptr %1163, i64 -8
  %1165 = load double, ptr %1164, align 8, !tbaa !12
  %1166 = fadd double %479, %1165
  %1167 = fcmp olt double %30, 0.000000e+00
  br i1 %1167, label %1168, label %1169

1168:                                             ; preds = %1162
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1169:                                             ; preds = %1162
  %1170 = call double @log(double noundef %30) #14, !tbaa !14
  %1171 = load i32, ptr %45, align 8, !tbaa !5
  %1172 = icmp eq i32 %1171, 0
  br i1 %1172, label %1173, label %1764

1173:                                             ; preds = %1169
  %1174 = fsub double %481, %29
  %1175 = fcmp oeq double %30, 0.000000e+00
  br i1 %1175, label %1176, label %1179

1176:                                             ; preds = %1173
  %1177 = fcmp oeq double %481, %29
  br i1 %1177, label %1179, label %1178

1178:                                             ; preds = %1176
  br label %1179

1179:                                             ; preds = %1173, %1176, %1178
  %1180 = phi double [ 1.000000e+00, %1176 ], [ %30, %1173 ], [ %30, %1178 ]
  %1181 = fdiv double %1174, %1180
  %1182 = fmul double %1181, %1181
  %1183 = fmul double %1182, 5.000000e-01
  %1184 = fsub double 0xBFED67F1C864BEB4, %1183
  %1185 = fcmp une double %481, %29
  %1186 = select i1 %1175, i1 %1185, i1 false
  %1187 = select i1 %1186, double 0.000000e+00, double %1170
  %1188 = fsub double %1184, %1187
  %1189 = fcmp olt double %480, 0.000000e+00
  br i1 %1189, label %1190, label %1191

1190:                                             ; preds = %1179
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1191:                                             ; preds = %1179
  %1192 = call double @log(double noundef %480) #14, !tbaa !14
  %1193 = load i32, ptr %45, align 8, !tbaa !5
  %1194 = icmp eq i32 %1193, 0
  br i1 %1194, label %1195, label %1764

1195:                                             ; preds = %1191
  %1196 = fcmp olt double %32, 0.000000e+00
  br i1 %1196, label %1197, label %1198

1197:                                             ; preds = %1195
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1198:                                             ; preds = %1195
  %1199 = call double @log(double noundef %32) #14, !tbaa !14
  %1200 = load i32, ptr %45, align 8, !tbaa !5
  %1201 = icmp eq i32 %1200, 0
  br i1 %1201, label %1202, label %1764

1202:                                             ; preds = %1198
  %1203 = fsub double %1192, %31
  %1204 = fcmp oeq double %32, 0.000000e+00
  br i1 %1204, label %1205, label %1208

1205:                                             ; preds = %1202
  %1206 = fcmp oeq double %1192, %31
  br i1 %1206, label %1208, label %1207

1207:                                             ; preds = %1205
  br label %1208

1208:                                             ; preds = %1202, %1205, %1207
  %1209 = phi double [ 1.000000e+00, %1205 ], [ %32, %1202 ], [ %32, %1207 ]
  %1210 = call double @log(double noundef %480) #14, !tbaa !14
  %1211 = load i32, ptr %45, align 8, !tbaa !5
  %1212 = icmp eq i32 %1211, 0
  br i1 %1212, label %1213, label %1764

1213:                                             ; preds = %1208
  %1214 = fdiv double %1203, %1209
  %1215 = fmul double %1214, %1214
  %1216 = fmul double %1215, 5.000000e-01
  %1217 = fsub double 0xBFED67F1C864BEB4, %1216
  %1218 = fcmp une double %1192, %31
  %1219 = select i1 %1204, i1 %1218, i1 false
  %1220 = select i1 %1219, double 0.000000e+00, double %1199
  %1221 = fsub double %1217, %1220
  %1222 = fsub double %1221, %1210
  %1223 = fadd double %1188, %1222
  %1224 = icmp slt i64 %25, 1
  br i1 %1224, label %1244, label %1225

1225:                                             ; preds = %1213
  %1226 = add nuw i64 %92, 2
  br label %1227

1227:                                             ; preds = %1225, %1234
  %1228 = phi double [ %1240, %1234 ], [ %1223, %1225 ]
  %1229 = phi i64 [ %1243, %1234 ], [ 1, %1225 ]
  %1230 = add i64 %1226, %1229
  %1231 = icmp slt i64 %1230, 1
  %1232 = icmp sgt i64 %1230, %1
  %1233 = or i1 %1231, %1232
  br i1 %1233, label %1247, label %1234

1234:                                             ; preds = %1227
  %1235 = getelementptr double, ptr %493, i64 %1230
  %1236 = load double, ptr %1235, align 8, !tbaa !12
  %1237 = fmul double %1236, %1236
  %1238 = fmul double %1237, 5.000000e-01
  %1239 = fsub double 0xBFED67F1C864BEB4, %1238
  %1240 = fadd double %1228, %1239
  %1241 = icmp ne i64 %1229, %25
  %1242 = zext i1 %1241 to i64
  %1243 = add nuw nsw i64 %1229, %1242
  br i1 %1241, label %1227, label %1244, !llvm.loop !52

1244:                                             ; preds = %1234, %1213
  %1245 = phi double [ %1223, %1213 ], [ %1240, %1234 ]
  %1246 = fadd double %1245, %1166
  br label %1248

1247:                                             ; preds = %1227
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1248:                                             ; preds = %1244, %1153
  %1249 = phi double [ 0.000000e+00, %1153 ], [ %1246, %1244 ]
  %1250 = load double, ptr %813, align 8, !tbaa !12
  %1251 = fcmp olt double %12, 0.000000e+00
  br i1 %1251, label %1252, label %1253

1252:                                             ; preds = %1248
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1253:                                             ; preds = %1248
  %1254 = call double @log(double noundef %12) #14, !tbaa !14
  %1255 = load i32, ptr %45, align 8, !tbaa !5
  %1256 = icmp eq i32 %1255, 0
  br i1 %1256, label %1257, label %1764

1257:                                             ; preds = %1253
  %1258 = fsub double %1250, %807
  %1259 = fcmp oeq double %12, 0.000000e+00
  %1260 = fcmp oeq double %1250, %807
  %1261 = select i1 %1259, i1 %1260, i1 false
  %1262 = select i1 %1261, double 1.000000e+00, double %12
  %1263 = fdiv double %1258, %1262
  %1264 = fmul double %1263, %1263
  %1265 = fmul double %1264, 5.000000e-01
  %1266 = fsub double 0xBFED67F1C864BEB4, %1265
  %1267 = fcmp une double %1250, %807
  %1268 = select i1 %1259, i1 %1267, i1 false
  %1269 = select i1 %1268, double 0.000000e+00, double %1254
  %1270 = fsub double %1266, %1269
  %1271 = fadd double %1082, %1249
  %1272 = fadd double %1084, %1271
  %1273 = fadd double %1154, %1272
  %1274 = fadd double %1155, %1273
  %1275 = fadd double %1274, %1270
  %1276 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %3, double noundef 0.000000e+00) #15
  %1277 = extractvalue { ptr, i64 } %1276, 0
  %1278 = extractvalue { ptr, i64 } %1276, 1
  %1279 = load i32, ptr %45, align 8, !tbaa !5
  %1280 = icmp eq i32 %1279, 0
  br i1 %1280, label %1281, label %1764

1281:                                             ; preds = %1257
  %1282 = icmp eq i64 %3, 0
  %1283 = getelementptr i8, ptr %4, i64 -8
  %1284 = getelementptr i8, ptr %1277, i64 -8
  br i1 %1282, label %1750, label %1285

1285:                                             ; preds = %1281
  %1286 = icmp eq i64 %36, 1
  %1287 = fmul double %37, %37
  %1288 = fdiv double 1.000000e+00, %1287
  %1289 = fcmp ogt double %1288, 0.000000e+00
  %1290 = fcmp ugt double %1288, 0x41D0000000000000
  %1291 = fadd double %1288, 3.000000e+00
  %1292 = fadd double %1288, 4.000000e+00
  %1293 = fadd double %1292, 3.000000e+00
  %1294 = fadd double %1288, 8.000000e+00
  %1295 = fadd double %1294, 3.000000e+00
  %1296 = fadd double %1288, 2.000000e+00
  %1297 = fadd double %1292, 2.000000e+00
  %1298 = fadd double %1294, 2.000000e+00
  %1299 = fadd double %1288, 1.000000e+00
  %1300 = fadd double %1292, 1.000000e+00
  %1301 = fadd double %1294, 1.000000e+00
  %1302 = fadd double %1288, 1.200000e+01
  %1303 = fadd double %1302, 1.000000e+00
  %1304 = fadd double %1302, 2.000000e+00
  %1305 = fadd double %1302, 3.000000e+00
  %1306 = fadd double %1288, 1.600000e+01
  %1307 = fadd double %1306, 3.000000e+00
  %1308 = fadd double %1288, 2.000000e+01
  %1309 = fadd double %1308, 3.000000e+00
  %1310 = fadd double %1288, 2.400000e+01
  %1311 = fadd double %1310, 3.000000e+00
  %1312 = fadd double %1306, 2.000000e+00
  %1313 = fadd double %1308, 2.000000e+00
  %1314 = fadd double %1310, 2.000000e+00
  %1315 = fadd double %1306, 1.000000e+00
  %1316 = fadd double %1308, 1.000000e+00
  %1317 = fadd double %1310, 1.000000e+00
  %1318 = fadd double %1288, 2.800000e+01
  %1319 = fadd double %1318, 1.000000e+00
  %1320 = fadd double %1318, 2.000000e+00
  %1321 = fadd double %1318, 3.000000e+00
  %1322 = fadd double %1288, 3.200000e+01
  %1323 = fadd double %1322, 3.000000e+00
  %1324 = fadd double %1288, 3.600000e+01
  %1325 = fadd double %1324, 3.000000e+00
  %1326 = fadd double %1288, 4.000000e+01
  %1327 = fadd double %1326, 3.000000e+00
  %1328 = fadd double %1322, 2.000000e+00
  %1329 = fadd double %1324, 2.000000e+00
  %1330 = fadd double %1326, 2.000000e+00
  %1331 = fadd double %1322, 1.000000e+00
  %1332 = fadd double %1324, 1.000000e+00
  %1333 = fadd double %1326, 1.000000e+00
  %1334 = fadd double %1288, 4.400000e+01
  %1335 = fadd double %1334, 1.000000e+00
  %1336 = fadd double %1334, 2.000000e+00
  %1337 = fadd double %1334, 3.000000e+00
  %1338 = fadd double %1288, 4.800000e+01
  %1339 = fadd double %1338, 3.000000e+00
  %1340 = fadd double %1288, 5.200000e+01
  %1341 = fadd double %1340, 3.000000e+00
  %1342 = fadd double %1288, 5.600000e+01
  %1343 = fadd double %1342, 3.000000e+00
  %1344 = fadd double %1338, 2.000000e+00
  %1345 = fadd double %1340, 2.000000e+00
  %1346 = fadd double %1342, 2.000000e+00
  %1347 = fadd double %1338, 1.000000e+00
  %1348 = fadd double %1340, 1.000000e+00
  %1349 = fadd double %1342, 1.000000e+00
  %1350 = fadd double %1288, 6.000000e+01
  %1351 = fadd double %1350, 1.000000e+00
  %1352 = fadd double %1350, 2.000000e+00
  %1353 = fadd double %1350, 3.000000e+00
  %1354 = fcmp oge double %1288, 2.560000e+02
  %1355 = fcmp one double %1288, 0x7FF0000000000000
  %1356 = and i1 %1354, %1355
  %1357 = call double @llvm.log.f64(double %1288)
  %1358 = fdiv double 1.000000e+00, %1288
  %1359 = fmul double %1358, %1358
  %1360 = fadd double %1357, -1.000000e+00
  %1361 = fadd double %1288, -5.000000e-01
  br label %1362

1362:                                             ; preds = %1742, %1285
  %1363 = phi i32 [ 0, %1285 ], [ %1739, %1742 ]
  %1364 = phi i64 [ 1, %1285 ], [ %1747, %1742 ]
  %1365 = icmp sgt i64 %1364, %5
  br i1 %1365, label %1366, label %1367

1366:                                             ; preds = %1362
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1367:                                             ; preds = %1362
  %1368 = getelementptr i64, ptr %1283, i64 %1364
  %1369 = load i64, ptr %1368, align 8, !tbaa !27
  %1370 = icmp slt i64 %1369, 1
  %1371 = icmp sgt i64 %1369, %990
  %1372 = select i1 %1370, i1 true, i1 %1371
  br i1 %1372, label %1373, label %1374

1373:                                             ; preds = %1367
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1374:                                             ; preds = %1367
  %1375 = getelementptr double, ptr %995, i64 %1369
  %1376 = load double, ptr %1375, align 8, !tbaa !12
  %1377 = icmp sgt i64 %1364, %3
  br i1 %1286, label %1378, label %1705

1378:                                             ; preds = %1374
  br i1 %1377, label %1379, label %1380

1379:                                             ; preds = %1378
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1380:                                             ; preds = %1378
  %1381 = getelementptr i64, ptr %775, i64 %1364
  %1382 = load i64, ptr %1381, align 8, !tbaa !27
  %1383 = icmp sgt i64 %1382, 0
  br i1 %1383, label %1384, label %1392

1384:                                             ; preds = %1380
  %1385 = uitofp nneg i64 %1382 to double
  %1386 = fadd double %1385, 1.000000e+00
  %1387 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1386) #15
  %1388 = load i32, ptr %45, align 8, !tbaa !5
  %1389 = icmp eq i32 %1388, 0
  br i1 %1389, label %1390, label %1764

1390:                                             ; preds = %1384
  %1391 = fneg double %1387
  br label %1396

1392:                                             ; preds = %1380
  %1393 = icmp sgt i64 %1382, -1
  br i1 %1393, label %1394, label %1696

1394:                                             ; preds = %1392
  %1395 = uitofp nneg i64 %1382 to double
  br label %1396

1396:                                             ; preds = %1394, %1390
  %1397 = phi double [ %1395, %1394 ], [ %1385, %1390 ]
  %1398 = phi i32 [ %1363, %1394 ], [ 0, %1390 ]
  %1399 = phi double [ 0.000000e+00, %1394 ], [ %1391, %1390 ]
  %1400 = fcmp oge double %1376, 0.000000e+00
  %1401 = and i1 %1289, %1400
  br i1 %1401, label %1402, label %1696

1402:                                             ; preds = %1396
  %1403 = icmp samesign ugt i64 %1382, 64
  %1404 = or i1 %1290, %1403
  %1405 = icmp eq i64 %1382, 0
  %1406 = or i1 %1404, %1405
  br i1 %1406, label %1636, label %1407

1407:                                             ; preds = %1402
  %1408 = icmp samesign ugt i64 %1382, 11
  %1409 = icmp samesign ugt i64 %1382, 3
  %1410 = select i1 %1409, double %1291, double 1.000000e+00
  %1411 = icmp samesign ugt i64 %1382, 7
  %1412 = select i1 %1411, double %1293, double 1.000000e+00
  %1413 = fmul double %1410, %1412
  %1414 = fmul double %1295, %1413
  %1415 = select i1 %1408, double %1414, double %1413
  %1416 = icmp samesign ugt i64 %1382, 10
  %1417 = icmp samesign ugt i64 %1382, 2
  %1418 = select i1 %1417, double %1296, double 1.000000e+00
  %1419 = icmp samesign ugt i64 %1382, 6
  %1420 = select i1 %1419, double %1297, double 1.000000e+00
  %1421 = fmul double %1418, %1420
  %1422 = fmul double %1298, %1421
  %1423 = select i1 %1416, double %1422, double %1421
  %1424 = icmp samesign ugt i64 %1382, 9
  %1425 = icmp eq i64 %1382, 1
  %1426 = select i1 %1425, double 1.000000e+00, double %1299
  %1427 = icmp samesign ugt i64 %1382, 5
  %1428 = select i1 %1427, double %1300, double 1.000000e+00
  %1429 = fmul double %1426, %1428
  %1430 = fmul double %1301, %1429
  %1431 = select i1 %1424, double %1430, double %1429
  %1432 = icmp samesign ugt i64 %1382, 8
  %1433 = icmp samesign ugt i64 %1382, 4
  %1434 = select i1 %1433, double %1292, double 1.000000e+00
  %1435 = fmul double %1288, %1434
  %1436 = select i1 %1432, double %1294, double 1.000000e+00
  %1437 = fmul double %1436, %1435
  %1438 = fmul double %1302, %1437
  %1439 = fmul double %1303, %1431
  %1440 = fmul double %1304, %1423
  %1441 = fmul double %1305, %1415
  %1442 = icmp samesign ult i64 %1382, 17
  br i1 %1442, label %1443, label %1463

1443:                                             ; preds = %1407
  %1444 = icmp eq i64 %1382, 16
  %1445 = select i1 %1444, double %1441, double %1415
  %1446 = icmp samesign ugt i64 %1382, 14
  %1447 = select i1 %1446, double %1440, double %1423
  %1448 = icmp samesign ugt i64 %1382, 13
  %1449 = select i1 %1448, double %1439, double %1431
  %1450 = icmp samesign ugt i64 %1382, 12
  %1451 = select i1 %1450, double %1438, double %1437
  %1452 = fmul double %1451, %1449
  %1453 = fmul double %1447, %1445
  %1454 = fmul double %1452, %1453
  %1455 = fcmp olt double %1454, 0.000000e+00
  br i1 %1455, label %1456, label %1457

1456:                                             ; preds = %1443
  store i32 4, ptr %45, align 8, !tbaa !5, !noalias !53
  br label %1764

1457:                                             ; preds = %1443
  %1458 = call double @log(double noundef %1454) #14, !tbaa !14, !noalias !53
  %1459 = load i32, ptr %45, align 8, !tbaa !5, !noalias !53
  %1460 = icmp eq i32 %1459, 0
  br i1 %1460, label %1461, label %1764

1461:                                             ; preds = %1457
  %1462 = fadd double %1458, 0.000000e+00
  br label %1636

1463:                                             ; preds = %1407
  %1464 = icmp samesign ugt i64 %1382, 27
  %1465 = icmp samesign ugt i64 %1382, 23
  %1466 = icmp samesign ugt i64 %1382, 19
  %1467 = fmul double %1307, %1441
  %1468 = select i1 %1466, double %1467, double %1441
  %1469 = fmul double %1309, %1468
  %1470 = select i1 %1465, double %1469, double %1468
  %1471 = fmul double %1311, %1470
  %1472 = select i1 %1464, double %1471, double %1470
  %1473 = icmp samesign ugt i64 %1382, 26
  %1474 = icmp samesign ugt i64 %1382, 22
  %1475 = icmp samesign ugt i64 %1382, 18
  %1476 = fmul double %1312, %1440
  %1477 = select i1 %1475, double %1476, double %1440
  %1478 = fmul double %1313, %1477
  %1479 = select i1 %1474, double %1478, double %1477
  %1480 = fmul double %1314, %1479
  %1481 = select i1 %1473, double %1480, double %1479
  %1482 = icmp samesign ugt i64 %1382, 25
  %1483 = icmp samesign ugt i64 %1382, 21
  %1484 = icmp eq i64 %1382, 17
  %1485 = fmul double %1315, %1439
  %1486 = select i1 %1484, double %1439, double %1485
  %1487 = fmul double %1316, %1486
  %1488 = select i1 %1483, double %1487, double %1486
  %1489 = fmul double %1317, %1488
  %1490 = select i1 %1482, double %1489, double %1488
  %1491 = icmp samesign ugt i64 %1382, 24
  %1492 = icmp samesign ugt i64 %1382, 20
  %1493 = fmul double %1306, %1438
  %1494 = fmul double %1308, %1493
  %1495 = select i1 %1492, double %1494, double %1493
  %1496 = fmul double %1310, %1495
  %1497 = select i1 %1491, double %1496, double %1495
  %1498 = icmp samesign ugt i64 %1382, 28
  %1499 = icmp samesign ugt i64 %1382, 29
  %1500 = icmp samesign ugt i64 %1382, 30
  %1501 = icmp samesign ugt i64 %1382, 31
  %1502 = fmul double %1318, %1497
  %1503 = select i1 %1498, double %1502, double %1497
  %1504 = fmul double %1319, %1490
  %1505 = select i1 %1499, double %1504, double %1490
  %1506 = fmul double %1320, %1481
  %1507 = select i1 %1500, double %1506, double %1481
  %1508 = fmul double %1321, %1472
  %1509 = select i1 %1501, double %1508, double %1472
  %1510 = fmul double %1503, %1505
  %1511 = fmul double %1507, %1509
  %1512 = fmul double %1510, %1511
  %1513 = fcmp olt double %1512, 0.000000e+00
  br i1 %1513, label %1514, label %1515

1514:                                             ; preds = %1463
  store i32 4, ptr %45, align 8, !tbaa !5, !noalias !56
  br label %1764

1515:                                             ; preds = %1463
  %1516 = call double @log(double noundef %1512) #14, !tbaa !14, !noalias !56
  %1517 = load i32, ptr %45, align 8, !tbaa !5, !noalias !61
  %1518 = icmp eq i32 %1517, 0
  br i1 %1518, label %1519, label %1764

1519:                                             ; preds = %1515
  %1520 = fadd double %1516, 0.000000e+00
  %1521 = icmp samesign ult i64 %1382, 33
  br i1 %1521, label %1636, label %1522

1522:                                             ; preds = %1519
  %1523 = icmp samesign ugt i64 %1382, 43
  %1524 = icmp samesign ugt i64 %1382, 35
  %1525 = select i1 %1524, double %1323, double 1.000000e+00
  %1526 = icmp samesign ugt i64 %1382, 39
  %1527 = select i1 %1526, double %1325, double 1.000000e+00
  %1528 = fmul double %1525, %1527
  %1529 = fmul double %1327, %1528
  %1530 = select i1 %1523, double %1529, double %1528
  %1531 = icmp samesign ugt i64 %1382, 42
  %1532 = icmp samesign ugt i64 %1382, 34
  %1533 = select i1 %1532, double %1328, double 1.000000e+00
  %1534 = icmp samesign ugt i64 %1382, 38
  %1535 = select i1 %1534, double %1329, double 1.000000e+00
  %1536 = fmul double %1533, %1535
  %1537 = fmul double %1330, %1536
  %1538 = select i1 %1531, double %1537, double %1536
  %1539 = icmp samesign ugt i64 %1382, 41
  %1540 = icmp eq i64 %1382, 33
  %1541 = select i1 %1540, double 1.000000e+00, double %1331
  %1542 = icmp samesign ugt i64 %1382, 37
  %1543 = select i1 %1542, double %1332, double 1.000000e+00
  %1544 = fmul double %1541, %1543
  %1545 = fmul double %1333, %1544
  %1546 = select i1 %1539, double %1545, double %1544
  %1547 = icmp samesign ugt i64 %1382, 40
  %1548 = icmp samesign ugt i64 %1382, 36
  %1549 = select i1 %1548, double %1324, double 1.000000e+00
  %1550 = fmul double %1322, %1549
  %1551 = fmul double %1326, %1550
  %1552 = select i1 %1547, double %1551, double %1550
  %1553 = fmul double %1334, %1552
  %1554 = fmul double %1335, %1546
  %1555 = fmul double %1336, %1538
  %1556 = fmul double %1337, %1530
  %1557 = icmp samesign ult i64 %1382, 49
  br i1 %1557, label %1558, label %1578

1558:                                             ; preds = %1522
  %1559 = icmp eq i64 %1382, 48
  %1560 = select i1 %1559, double %1556, double %1530
  %1561 = icmp samesign ugt i64 %1382, 46
  %1562 = select i1 %1561, double %1555, double %1538
  %1563 = icmp samesign ugt i64 %1382, 45
  %1564 = select i1 %1563, double %1554, double %1546
  %1565 = icmp samesign ugt i64 %1382, 44
  %1566 = select i1 %1565, double %1553, double %1552
  %1567 = fmul double %1566, %1564
  %1568 = fmul double %1562, %1560
  %1569 = fmul double %1567, %1568
  %1570 = fcmp olt double %1569, 0.000000e+00
  br i1 %1570, label %1571, label %1572

1571:                                             ; preds = %1558
  store i32 4, ptr %45, align 8, !tbaa !5, !noalias !62
  br label %1764

1572:                                             ; preds = %1558
  %1573 = call double @log(double noundef %1569) #14, !tbaa !14, !noalias !62
  %1574 = load i32, ptr %45, align 8, !tbaa !5, !noalias !62
  %1575 = icmp eq i32 %1574, 0
  br i1 %1575, label %1576, label %1764

1576:                                             ; preds = %1572
  %1577 = fadd double %1520, %1573
  br label %1636

1578:                                             ; preds = %1522
  %1579 = icmp samesign ugt i64 %1382, 59
  %1580 = icmp samesign ugt i64 %1382, 55
  %1581 = icmp samesign ugt i64 %1382, 51
  %1582 = fmul double %1339, %1556
  %1583 = select i1 %1581, double %1582, double %1556
  %1584 = fmul double %1341, %1583
  %1585 = select i1 %1580, double %1584, double %1583
  %1586 = fmul double %1343, %1585
  %1587 = select i1 %1579, double %1586, double %1585
  %1588 = icmp samesign ugt i64 %1382, 58
  %1589 = icmp samesign ugt i64 %1382, 54
  %1590 = icmp samesign ugt i64 %1382, 50
  %1591 = fmul double %1344, %1555
  %1592 = select i1 %1590, double %1591, double %1555
  %1593 = fmul double %1345, %1592
  %1594 = select i1 %1589, double %1593, double %1592
  %1595 = fmul double %1346, %1594
  %1596 = select i1 %1588, double %1595, double %1594
  %1597 = icmp samesign ugt i64 %1382, 57
  %1598 = icmp samesign ugt i64 %1382, 53
  %1599 = icmp eq i64 %1382, 49
  %1600 = fmul double %1347, %1554
  %1601 = select i1 %1599, double %1554, double %1600
  %1602 = fmul double %1348, %1601
  %1603 = select i1 %1598, double %1602, double %1601
  %1604 = fmul double %1349, %1603
  %1605 = select i1 %1597, double %1604, double %1603
  %1606 = icmp samesign ugt i64 %1382, 56
  %1607 = icmp samesign ugt i64 %1382, 52
  %1608 = fmul double %1338, %1553
  %1609 = fmul double %1340, %1608
  %1610 = select i1 %1607, double %1609, double %1608
  %1611 = fmul double %1342, %1610
  %1612 = select i1 %1606, double %1611, double %1610
  %1613 = icmp samesign ugt i64 %1382, 60
  %1614 = icmp samesign ugt i64 %1382, 61
  %1615 = icmp samesign ugt i64 %1382, 62
  %1616 = icmp samesign ugt i64 %1382, 63
  %1617 = fmul double %1350, %1612
  %1618 = select i1 %1613, double %1617, double %1612
  %1619 = fmul double %1351, %1605
  %1620 = select i1 %1614, double %1619, double %1605
  %1621 = fmul double %1352, %1596
  %1622 = select i1 %1615, double %1621, double %1596
  %1623 = fmul double %1353, %1587
  %1624 = select i1 %1616, double %1623, double %1587
  %1625 = fmul double %1618, %1620
  %1626 = fmul double %1622, %1624
  %1627 = fmul double %1625, %1626
  %1628 = fcmp olt double %1627, 0.000000e+00
  br i1 %1628, label %1629, label %1630

1629:                                             ; preds = %1578
  store i32 4, ptr %45, align 8, !tbaa !5, !noalias !65
  br label %1764

1630:                                             ; preds = %1578
  %1631 = call double @log(double noundef %1627) #14, !tbaa !14, !noalias !65
  %1632 = load i32, ptr %45, align 8, !tbaa !5, !noalias !65
  %1633 = icmp eq i32 %1632, 0
  br i1 %1633, label %1634, label %1764

1634:                                             ; preds = %1630
  %1635 = fadd double %1520, %1631
  br label %1636

1636:                                             ; preds = %1461, %1402, %1519, %1634, %1576
  %1637 = phi double [ %1462, %1461 ], [ 0.000000e+00, %1402 ], [ %1577, %1576 ], [ %1635, %1634 ], [ %1520, %1519 ]
  br i1 %1404, label %1638, label %1673

1638:                                             ; preds = %1636
  br i1 %1356, label %1639, label %1661

1639:                                             ; preds = %1638
  %1640 = fdiv double %1397, %1288
  %1641 = call double @log1p(double noundef %1640) #14, !tbaa !14, !noalias !68
  %1642 = load i32, ptr %45, align 8, !tbaa !5
  %1643 = icmp eq i32 %1642, 0
  br i1 %1643, label %1644, label %1764

1644:                                             ; preds = %1639
  %1645 = fadd double %1640, 1.000000e+00
  %1646 = fdiv double %1640, %1645
  %1647 = fmul double %1358, %1646
  %1648 = fdiv double %1358, %1645
  %1649 = fmul double %1648, %1648
  %1650 = fadd double %1359, %1649
  %1651 = fmul double %1358, %1648
  %1652 = fadd double %1651, %1650
  %1653 = fdiv double %1652, 3.600000e+02
  %1654 = fsub double 0x3FB5555555555555, %1653
  %1655 = fmul double %1647, %1654
  %1656 = fadd double %1360, %1641
  %1657 = fmul double %1656, %1397
  %1658 = fmul double %1361, %1641
  %1659 = fadd double %1658, %1657
  %1660 = fsub double %1659, %1655
  br label %1673

1661:                                             ; preds = %1638
  %1662 = fadd double %1288, %1397
  %1663 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1662) #15
  %1664 = load i32, ptr %45, align 8, !tbaa !5
  %1665 = icmp eq i32 %1664, 0
  br i1 %1665, label %1666, label %1764

1666:                                             ; preds = %1661
  %1667 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1288) #15
  %1668 = load i32, ptr %45, align 8, !tbaa !5
  %1669 = icmp eq i32 %1668, 0
  %1670 = fsub double %1663, %1667
  %1671 = select i1 %1669, double %1670, double 0.000000e+00
  %1672 = icmp eq i32 %1668, 0
  br i1 %1672, label %1673, label %1764

1673:                                             ; preds = %1644, %1636, %1666
  %1674 = phi double [ %1671, %1666 ], [ %1637, %1636 ], [ %1660, %1644 ]
  %1675 = fdiv double %1376, %1288
  %1676 = fcmp olt double %1675, -1.000000e+00
  br i1 %1676, label %1677, label %1678

1677:                                             ; preds = %1673
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1678:                                             ; preds = %1673
  %1679 = call double @log1p(double noundef %1675) #14, !tbaa !14
  %1680 = load i32, ptr %45, align 8, !tbaa !5
  %1681 = icmp eq i32 %1680, 0
  br i1 %1681, label %1682, label %1764

1682:                                             ; preds = %1678
  %1683 = fmul double %1288, %1679
  %1684 = fsub double %1674, %1683
  br i1 %1405, label %1685, label %1687

1685:                                             ; preds = %1682
  %1686 = fadd double %1684, 0.000000e+00
  br label %1696

1687:                                             ; preds = %1682
  %1688 = fdiv double %1288, %1376
  %1689 = fcmp olt double %1688, -1.000000e+00
  br i1 %1689, label %1690, label %1691

1690:                                             ; preds = %1687
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1691:                                             ; preds = %1687
  %1692 = call double @log1p(double noundef %1688) #14, !tbaa !14
  %1693 = load i32, ptr %45, align 8, !tbaa !5
  %1694 = freeze i32 %1693
  %1695 = icmp eq i32 %1694, 0
  br i1 %1695, label %1701, label %1733

1696:                                             ; preds = %1396, %1392, %1685
  %1697 = phi i32 [ 0, %1685 ], [ %1363, %1392 ], [ %1398, %1396 ]
  %1698 = phi double [ %1399, %1685 ], [ 0.000000e+00, %1392 ], [ %1399, %1396 ]
  %1699 = phi double [ %1686, %1685 ], [ 0xFFF0000000000000, %1392 ], [ 0xFFF0000000000000, %1396 ]
  %1700 = fadd double %1698, %1699
  br label %1737

1701:                                             ; preds = %1691
  %1702 = fmul double %1397, %1692
  %1703 = fsub double %1684, %1702
  %1704 = fadd double %1399, %1703
  br label %1733

1705:                                             ; preds = %1374
  br i1 %1377, label %1706, label %1707

1706:                                             ; preds = %1705
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1707:                                             ; preds = %1705
  %1708 = getelementptr i64, ptr %775, i64 %1364
  %1709 = load i64, ptr %1708, align 8, !tbaa !27
  %1710 = icmp sgt i64 %1709, -1
  br i1 %1710, label %1711, label %1737

1711:                                             ; preds = %1707
  %1712 = icmp eq i64 %1709, 0
  br i1 %1712, label %1713, label %1715

1713:                                             ; preds = %1711
  %1714 = fneg double %1376
  br label %1737

1715:                                             ; preds = %1711
  %1716 = fcmp olt double %1376, 0.000000e+00
  br i1 %1716, label %1717, label %1718

1717:                                             ; preds = %1715
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1764

1718:                                             ; preds = %1715
  %1719 = call double @log(double noundef %1376) #14, !tbaa !14
  %1720 = load i32, ptr %45, align 8, !tbaa !5
  %1721 = icmp eq i32 %1720, 0
  br i1 %1721, label %1722, label %1764

1722:                                             ; preds = %1718
  %1723 = uitofp nneg i64 %1709 to double
  %1724 = fadd double %1723, 1.000000e+00
  %1725 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1724) #15
  %1726 = load i32, ptr %45, align 8, !tbaa !5
  %1727 = freeze i32 %1726
  %1728 = icmp eq i32 %1727, 0
  br i1 %1728, label %1729, label %1733

1729:                                             ; preds = %1722
  %1730 = fmul double %1719, %1723
  %1731 = fsub double %1730, %1376
  %1732 = fsub double %1731, %1725
  br label %1733

1733:                                             ; preds = %1729, %1722, %1701, %1691
  %1734 = phi i32 [ %1694, %1691 ], [ %1694, %1701 ], [ %1727, %1722 ], [ %1727, %1729 ]
  %1735 = phi double [ 0.000000e+00, %1691 ], [ %1704, %1701 ], [ 0.000000e+00, %1722 ], [ %1732, %1729 ]
  %1736 = icmp eq i32 %1734, 0
  br i1 %1736, label %1737, label %1764

1737:                                             ; preds = %1707, %1713, %1696, %1733
  %1738 = phi double [ %1735, %1733 ], [ %1700, %1696 ], [ 0xFFF0000000000000, %1707 ], [ %1714, %1713 ]
  %1739 = phi i32 [ %1734, %1733 ], [ %1697, %1696 ], [ %1363, %1707 ], [ %1363, %1713 ]
  %1740 = icmp sgt i64 %1364, %1278
  br i1 %1740, label %1741, label %1742

1741:                                             ; preds = %1737
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1764

1742:                                             ; preds = %1737
  %1743 = fmul double %16, %1738
  %1744 = getelementptr double, ptr %1284, i64 %1364
  store double %1743, ptr %1744, align 8, !tbaa !12
  %1745 = icmp ne i64 %1364, %3
  %1746 = zext i1 %1745 to i64
  %1747 = add nuw nsw i64 %1364, %1746
  br i1 %1745, label %1362, label %1748, !llvm.loop !71

1748:                                             ; preds = %1742
  %1749 = icmp eq i32 %1739, 0
  br i1 %1749, label %1750, label %1764

1750:                                             ; preds = %1281, %1748
  %1751 = shl nsw i64 %1278, 3
  %1752 = getelementptr inbounds i8, ptr %1277, i64 %1751
  %1753 = icmp eq i64 %1278, 0
  br i1 %1753, label %1761, label %1754

1754:                                             ; preds = %1750, %1754
  %1755 = phi double [ %1758, %1754 ], [ 0.000000e+00, %1750 ]
  %1756 = phi ptr [ %1759, %1754 ], [ %1277, %1750 ]
  %1757 = load double, ptr %1756, align 8, !tbaa !12
  %1758 = fadd double %1755, %1757
  %1759 = getelementptr inbounds nuw i8, ptr %1756, i64 8
  %1760 = icmp eq ptr %1759, %1752
  br i1 %1760, label %1761, label %1754, !llvm.loop !72

1761:                                             ; preds = %1754, %1750
  %1762 = phi double [ 0.000000e+00, %1750 ], [ %1758, %1754 ]
  %1763 = fadd double %1275, %1762
  br label %1764

1764:                                             ; preds = %879, %898, %889, %939, %1027, %1131, %1718, %1639, %1630, %1572, %1515, %1457, %1678, %1666, %1661, %1384, %1733, %1717, %1629, %1571, %1514, %1456, %1690, %1677, %1706, %1379, %1100, %1099, %1090, %1130, %1126, %935, %1247, %1373, %1366, %1741, %1035, %1026, %1006, %1011, %1047, %977, %971, %870, %1208, %1168, %1169, %1197, %1190, %1191, %1198, %900, %906, %897, %891, %1257, %1748, %1161, %1054, %988, %985, %958, %834, %847, %955, %954, %812, %811, %1064, %1063, %1253, %1252, %1761, %1087, %1059, %821
  %1765 = phi double [ 0.000000e+00, %821 ], [ 0.000000e+00, %1059 ], [ 0.000000e+00, %1064 ], [ 0.000000e+00, %1063 ], [ 0.000000e+00, %1087 ], [ 0.000000e+00, %1247 ], [ 0.000000e+00, %1253 ], [ 0.000000e+00, %1252 ], [ %1763, %1761 ], [ 0.000000e+00, %811 ], [ 0.000000e+00, %812 ], [ 0.000000e+00, %954 ], [ 0.000000e+00, %955 ], [ 0.000000e+00, %847 ], [ 0.000000e+00, %834 ], [ 0.000000e+00, %958 ], [ 0.000000e+00, %985 ], [ 0.000000e+00, %988 ], [ 0.000000e+00, %1054 ], [ 0.000000e+00, %1161 ], [ 0.000000e+00, %1748 ], [ 0.000000e+00, %1257 ], [ 0.000000e+00, %891 ], [ 0.000000e+00, %897 ], [ 0.000000e+00, %906 ], [ 0.000000e+00, %900 ], [ 0.000000e+00, %1198 ], [ 0.000000e+00, %1191 ], [ 0.000000e+00, %1190 ], [ 0.000000e+00, %1197 ], [ 0.000000e+00, %1169 ], [ 0.000000e+00, %1168 ], [ 0.000000e+00, %1208 ], [ 0.000000e+00, %870 ], [ 0.000000e+00, %971 ], [ 0.000000e+00, %977 ], [ 0.000000e+00, %1047 ], [ 0.000000e+00, %1011 ], [ 0.000000e+00, %1006 ], [ 0.000000e+00, %1026 ], [ 0.000000e+00, %1035 ], [ 0.000000e+00, %1741 ], [ 0.000000e+00, %1366 ], [ 0.000000e+00, %1373 ], [ 0.000000e+00, %935 ], [ 0.000000e+00, %1126 ], [ 0.000000e+00, %1130 ], [ 0.000000e+00, %1090 ], [ 0.000000e+00, %1099 ], [ 0.000000e+00, %1100 ], [ 0.000000e+00, %1379 ], [ 0.000000e+00, %1706 ], [ 0.000000e+00, %1677 ], [ 0.000000e+00, %1690 ], [ 0.000000e+00, %1456 ], [ 0.000000e+00, %1514 ], [ 0.000000e+00, %1571 ], [ 0.000000e+00, %1629 ], [ 0.000000e+00, %1717 ], [ 0.000000e+00, %1733 ], [ 0.000000e+00, %1384 ], [ 0.000000e+00, %1661 ], [ 0.000000e+00, %1666 ], [ 0.000000e+00, %1678 ], [ 0.000000e+00, %1457 ], [ 0.000000e+00, %1515 ], [ 0.000000e+00, %1572 ], [ 0.000000e+00, %1630 ], [ 0.000000e+00, %1639 ], [ 0.000000e+00, %1718 ], [ 0.000000e+00, %1131 ], [ 0.000000e+00, %1027 ], [ 0.000000e+00, %939 ], [ 0.000000e+00, %889 ], [ 0.000000e+00, %898 ], [ 0.000000e+00, %879 ]
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %44) #13
  br label %1766

1766:                                             ; preds = %382, %1764
  %1767 = phi double [ %1765, %1764 ], [ 0.000000e+00, %382 ]
  %1768 = load i32, ptr %45, align 8, !tbaa !5
  %1769 = icmp eq i32 %1768, 0
  br i1 %1769, label %1770, label %1771

1770:                                             ; preds = %1766
  store double %1767, ptr %39, align 8, !tbaa !12
  br label %1771

1771:                                             ; preds = %236, %330, %324, %624, %755, %393, %339, %329, %323, %314, %408, %387, %381, %497, %505, %508, %623, %632, %156, %754, %701, %780, %649, %679, %672, %663, %524, %531, %552, %592, %585, %600, %597, %584, %442, %461, %469, %423, %246, %274, %166, %157, %177, %193, %102, %116, %114, %155, %128, %132, %256, %222, %209, %257, %223, %203, %285, %292, %350, %414, %356, %417, %475, %478, %565, %610, %657, %711, %797, %796, %53, %67, %81, %801, %640, %88, %74, %60, %1770, %1766
  %1772 = getelementptr inbounds nuw i8, ptr %45, i64 8
  %1773 = load ptr, ptr %1772, align 8, !tbaa !73
  %1774 = icmp eq ptr %1773, null
  br i1 %1774, label %1781, label %1775

1775:                                             ; preds = %1771, %1775
  %1776 = phi ptr [ %1778, %1775 ], [ %1773, %1771 ]
  %1777 = getelementptr inbounds nuw i8, ptr %1776, i64 8
  %1778 = load ptr, ptr %1777, align 8, !tbaa !74
  %1779 = load ptr, ptr %1776, align 8, !tbaa !76
  call void @free(ptr noundef %1779) #14
  call void @free(ptr noundef nonnull %1776) #14
  %1780 = icmp eq ptr %1778, null
  br i1 %1780, label %1781, label %1775, !llvm.loop !77

1781:                                             ; preds = %1775, %1771
  %1782 = load i32, ptr %45, align 8, !tbaa !5
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %45) #13
  br label %1783

1783:                                             ; preds = %40, %1781
  %1784 = phi i32 [ %1782, %1781 ], [ 1, %40 ]
  ret i32 %1784
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.start.p0(i64 immarg, ptr captures(none)) #1

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(argmem: write)
declare void @llvm.memset.p0.i64(ptr writeonly captures(none), i8, i64, i1 immarg) #2

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite)
declare void @llvm.lifetime.end.p0(i64 immarg, ptr captures(none)) #1

; Function Attrs: mustprogress uwtable
define dso_local double @rk_epinow2_nb2_density_raw(ptr noundef readonly captures(address_is_null) %0, i64 noundef %1, ptr noundef readonly captures(address_is_null) %2, i64 noundef %3, ptr noundef readonly captures(address_is_null) %4, i64 noundef %5, ptr noundef readonly captures(address_is_null) %6, i64 noundef %7, i64 noundef %8, i64 noundef %9, double noundef %10, double noundef %11, double noundef %12, i64 noundef %13, double noundef %14, i64 noundef %15, double noundef %16, i64 noundef %17, double noundef %18, ptr noundef readonly captures(address_is_null) %19, i64 noundef %20) #0 {
  %22 = alloca double, align 8
  call void @llvm.lifetime.start.p0(i64 8, ptr nonnull %22) #13
  store double 0.000000e+00, ptr %22, align 8, !tbaa !12
  %23 = call i32 @rk_epinow2_nb2_status_raw(ptr noundef %0, i64 noundef %1, ptr noundef %2, i64 noundef %3, ptr noundef %4, i64 noundef %5, ptr noundef %6, i64 noundef %7, i64 noundef %8, i64 noundef %9, double noundef %10, double noundef %11, double noundef %12, i64 noundef %13, double noundef %14, i64 noundef %15, double noundef %16, i64 noundef 0, ptr noundef %19, i64 noundef %20, i64 noundef %8, ptr noundef null, i64 noundef 0, double noundef 1.000000e-01, i1 noundef zeroext false, i64 noundef 1, double noundef 1.500000e+00, i1 noundef zeroext false, i64 noundef 0, double noundef 0.000000e+00, double noundef 2.000000e-01, double noundef 0.000000e+00, double noundef 5.000000e-01, i1 noundef zeroext true, double noundef 0.000000e+00, double noundef 0x7FF0000000000000, i64 noundef %17, double noundef %18, i1 noundef zeroext false, ptr noundef nonnull %22) #15
  %24 = icmp eq i32 %23, 0
  %25 = load double, ptr %22, align 8
  %26 = select i1 %24, double %25, double 0x7FF8000000000000
  call void @llvm.lifetime.end.p0(i64 8, ptr nonnull %22) #13
  ret double %26
}

; Function Attrs: mustprogress uwtable
define dso_local void @rk_epinow2_nb2_gradient_raw(ptr noundef %0, i64 noundef %1, ptr noundef %2, i64 noundef %3, ptr noundef %4, i64 noundef %5, ptr noundef %6, i64 noundef %7, i64 noundef %8, i64 noundef %9, double noundef %10, double noundef %11, double noundef %12, i64 noundef %13, double noundef %14, i64 noundef %15, double noundef %16, i64 noundef %17, double noundef %18, ptr noundef %19, i64 noundef %20, ptr noundef %21) local_unnamed_addr #0 {
  %23 = icmp sgt i64 %1, 0
  br i1 %23, label %24, label %26

24:                                               ; preds = %22
  %25 = shl nuw i64 %1, 3
  tail call void @llvm.memset.p0.i64(ptr align 8 %21, i8 0, i64 %25, i1 false), !tbaa !12
  br label %26

26:                                               ; preds = %24, %22
  %27 = load i32, ptr @enzyme_dup, align 4, !tbaa !14
  %28 = load i32, ptr @enzyme_const, align 4, !tbaa !14
  tail call void (ptr, ...) @__enzyme_autodiff(ptr noundef nonnull @rk_epinow2_nb2_density_raw, i32 noundef %27, ptr noundef %0, ptr noundef %21, i32 noundef %28, i64 noundef %1, i32 noundef %28, ptr noundef %2, i32 noundef %28, i64 noundef %3, i32 noundef %28, ptr noundef %4, i32 noundef %28, i64 noundef %5, i32 noundef %28, ptr noundef %6, i32 noundef %28, i64 noundef %7, i32 noundef %28, i64 noundef %8, i32 noundef %28, i64 noundef %9, i32 noundef %28, double noundef %10, i32 noundef %28, double noundef %11, i32 noundef %28, double noundef %12, i32 noundef %28, i64 noundef %13, i32 noundef %28, double noundef %14, i32 noundef %28, i64 noundef %15, i32 noundef %28, double noundef %16, i32 noundef %28, i64 noundef %17, i32 noundef %28, double noundef %18, i32 noundef %28, ptr noundef %19, i32 noundef %28, i64 noundef %20) #15
  ret void
}

declare void @__enzyme_autodiff(ptr noundef, ...) local_unnamed_addr #3

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @exp(double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare double @llvm.fabs.f64(double) #5

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @log1p(double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress nounwind uwtable
define linkonce_odr dso_local { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %0, i64 noundef %1, double noundef %2) local_unnamed_addr #6 comdat {
  %4 = load i32, ptr %0, align 8, !tbaa !5
  %5 = icmp eq i32 %4, 0
  br i1 %5, label %6, label %29

6:                                                ; preds = %3
  %7 = icmp ugt i64 %1, 2305843009213693951
  br i1 %7, label %27, label %8

8:                                                ; preds = %6
  %9 = icmp eq i64 %1, 0
  br i1 %9, label %29, label %10

10:                                               ; preds = %8
  %11 = tail call noalias dereferenceable_or_null(16) ptr @malloc(i64 noundef 16) #16
  %12 = icmp eq ptr %11, null
  br i1 %12, label %27, label %13

13:                                               ; preds = %10
  %14 = shl nuw i64 %1, 3
  %15 = tail call noalias ptr @malloc(i64 noundef %14) #16
  %16 = icmp eq ptr %15, null
  br i1 %16, label %17, label %18

17:                                               ; preds = %13
  tail call void @free(ptr noundef nonnull %11) #14
  br label %27

18:                                               ; preds = %13
  store ptr %15, ptr %11, align 8, !tbaa !76
  %19 = getelementptr inbounds nuw i8, ptr %0, i64 8
  %20 = load ptr, ptr %19, align 8, !tbaa !73
  %21 = getelementptr inbounds nuw i8, ptr %11, i64 8
  store ptr %20, ptr %21, align 8, !tbaa !74
  store ptr %11, ptr %19, align 8, !tbaa !73
  br label %22

22:                                               ; preds = %18, %22
  %23 = phi i64 [ %25, %22 ], [ 0, %18 ]
  %24 = getelementptr inbounds nuw double, ptr %15, i64 %23
  store double %2, ptr %24, align 8, !tbaa !12
  %25 = add nuw nsw i64 %23, 1
  %26 = icmp eq i64 %25, %1
  br i1 %26, label %29, label %22, !llvm.loop !78

27:                                               ; preds = %10, %6, %17
  %28 = phi i32 [ 5, %17 ], [ 2, %6 ], [ 5, %10 ]
  store i32 %28, ptr %0, align 8, !tbaa !5
  br label %29

29:                                               ; preds = %22, %27, %8, %3
  %30 = phi ptr [ null, %3 ], [ null, %8 ], [ null, %27 ], [ %15, %22 ]
  %31 = phi i64 [ 0, %3 ], [ 0, %8 ], [ 0, %27 ], [ %1, %22 ]
  %32 = insertvalue { ptr, i64 } poison, ptr %30, 0
  %33 = insertvalue { ptr, i64 } %32, i64 %31, 1
  ret { ptr, i64 } %33
}

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr noalias readonly captures(none), i64, i1 immarg) #7

; Function Attrs: mustprogress nofree nounwind willreturn allockind("alloc,uninitialized") allocsize(0) memory(inaccessiblemem: readwrite)
declare noalias noundef ptr @malloc(i64 noundef) local_unnamed_addr #8

; Function Attrs: mustprogress nounwind willreturn allockind("free") memory(argmem: readwrite, inaccessiblemem: readwrite)
declare void @free(ptr allocptr noundef captures(none)) local_unnamed_addr #9

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @sqrt(double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @pow(double noundef, double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @sin(double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress uwtable
define linkonce_odr dso_local noundef double @_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E(ptr %0, i64 %1) local_unnamed_addr #0 comdat {
  %3 = load double, ptr %0, align 8, !tbaa !12
  %4 = shl nuw nsw i64 %1, 3
  %5 = getelementptr inbounds nuw i8, ptr %0, i64 %4
  %6 = icmp eq i64 %1, 1
  %7 = fcmp uno double %3, 0.000000e+00
  %8 = select i1 %6, i1 true, i1 %7
  br i1 %8, label %30, label %9

9:                                                ; preds = %2
  %10 = getelementptr inbounds nuw i8, ptr %0, i64 8
  br label %11

11:                                               ; preds = %9, %16
  %12 = phi ptr [ %26, %16 ], [ %10, %9 ]
  %13 = phi double [ %25, %16 ], [ %3, %9 ]
  %14 = load double, ptr %12, align 8, !tbaa !12
  %15 = fcmp uno double %14, 0.000000e+00
  br i1 %15, label %30, label %16

16:                                               ; preds = %11
  %17 = fcmp une double %14, %13
  %18 = fcmp une double %14, 0.000000e+00
  %19 = or i1 %17, %18
  %20 = bitcast double %14 to i64
  %21 = icmp slt i64 %20, 0
  %22 = or i1 %19, %21
  %23 = select i1 %22, double %13, double %14
  %24 = fcmp ogt double %14, %23
  %25 = select i1 %24, double %14, double %23
  %26 = getelementptr inbounds nuw i8, ptr %12, i64 8
  %27 = icmp eq ptr %26, %5
  %28 = fcmp uno double %25, 0.000000e+00
  %29 = select i1 %27, i1 true, i1 %28
  br i1 %29, label %30, label %11, !llvm.loop !79

30:                                               ; preds = %16, %11, %2
  %31 = phi double [ %3, %2 ], [ %14, %11 ], [ %25, %16 ]
  ret double %31
}

; Function Attrs: mustprogress nounwind uwtable
define linkonce_odr dso_local { ptr, i64 } @_ZN6rk_cpp12array_valuesIdEENS_5arrayIT_EERNS_7contextESt16initializer_listIS2_E(ptr noundef nonnull align 8 dereferenceable(16) %0, ptr %1, i64 %2) local_unnamed_addr #6 comdat {
  %4 = load i32, ptr %0, align 8, !tbaa !5
  %5 = icmp eq i32 %4, 0
  br i1 %5, label %6, label %29

6:                                                ; preds = %3
  %7 = icmp ugt i64 %2, 2305843009213693951
  br i1 %7, label %20, label %8

8:                                                ; preds = %6
  %9 = icmp eq i64 %2, 0
  br i1 %9, label %10, label %12

10:                                               ; preds = %8
  %11 = insertvalue { ptr, i64 } { ptr null, i64 poison }, i64 %2, 1
  br label %29

12:                                               ; preds = %8
  %13 = tail call noalias dereferenceable_or_null(16) ptr @malloc(i64 noundef 16) #16
  %14 = icmp eq ptr %13, null
  br i1 %14, label %20, label %15

15:                                               ; preds = %12
  %16 = shl nuw i64 %2, 3
  %17 = tail call noalias ptr @malloc(i64 noundef %16) #16
  %18 = icmp eq ptr %17, null
  br i1 %18, label %19, label %22

19:                                               ; preds = %15
  tail call void @free(ptr noundef nonnull %13) #14
  br label %20

20:                                               ; preds = %19, %12, %6
  %21 = phi i32 [ 5, %19 ], [ 2, %6 ], [ 5, %12 ]
  store i32 %21, ptr %0, align 8, !tbaa !5
  br label %29

22:                                               ; preds = %15
  store ptr %17, ptr %13, align 8, !tbaa !76
  %23 = getelementptr inbounds nuw i8, ptr %0, i64 8
  %24 = load ptr, ptr %23, align 8, !tbaa !73
  %25 = getelementptr inbounds nuw i8, ptr %13, i64 8
  store ptr %24, ptr %25, align 8, !tbaa !74
  store ptr %13, ptr %23, align 8, !tbaa !73
  %26 = insertvalue { ptr, i64 } poison, ptr %17, 0
  %27 = insertvalue { ptr, i64 } %26, i64 %2, 1
  %28 = shl nuw i64 %2, 3
  tail call void @llvm.memcpy.p0.p0.i64(ptr nonnull align 8 %17, ptr align 8 %1, i64 %28, i1 false), !tbaa !12
  br label %29

29:                                               ; preds = %10, %22, %20, %3
  %30 = phi { ptr, i64 } [ zeroinitializer, %3 ], [ zeroinitializer, %20 ], [ %27, %22 ], [ %11, %10 ]
  ret { ptr, i64 } %30
}

declare i32 @__gxx_personality_v0(...)

; Function Attrs: inlinehint mustprogress nounwind uwtable
define linkonce_odr dso_local noundef i64 @_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl(ptr noundef nonnull align 8 dereferenceable(16) %0, ptr noundef nonnull align 8 dereferenceable(16) %1, i64 noundef %2) local_unnamed_addr #10 comdat {
  %4 = load i32, ptr %0, align 8, !tbaa !5
  %5 = icmp eq i32 %4, 0
  br i1 %5, label %6, label %26

6:                                                ; preds = %3
  %7 = getelementptr inbounds nuw i8, ptr %1, i64 8
  %8 = load i64, ptr %7, align 8, !tbaa !38
  %9 = load i64, ptr %1, align 8, !tbaa !40
  %10 = icmp slt i64 %8, %9
  br i1 %10, label %17, label %11

11:                                               ; preds = %6
  %12 = sub i64 %8, %9
  %13 = icmp ugt i64 %12, 9223372036854775806
  br i1 %13, label %14, label %15

14:                                               ; preds = %11
  store i32 8, ptr %0, align 8, !tbaa !5
  br label %26

15:                                               ; preds = %11
  %16 = add nuw nsw i64 %12, 1
  br label %17

17:                                               ; preds = %15, %6
  %18 = phi i64 [ %16, %15 ], [ 0, %6 ]
  %19 = icmp slt i64 %2, 1
  %20 = icmp sgt i64 %2, %18
  %21 = or i1 %19, %20
  br i1 %21, label %22, label %23

22:                                               ; preds = %17
  store i32 3, ptr %0, align 8, !tbaa !5
  br label %26

23:                                               ; preds = %17
  %24 = add nsw i64 %2, -1
  %25 = add nsw i64 %24, %9
  br label %26

26:                                               ; preds = %14, %3, %23, %22
  %27 = phi i64 [ 0, %22 ], [ %25, %23 ], [ 0, %3 ], [ 0, %14 ]
  ret i64 %27
}

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @log(double noundef) local_unnamed_addr #4

; Function Attrs: mustprogress nounwind uwtable
define linkonce_odr dso_local noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %0, double noundef %1) local_unnamed_addr #6 comdat {
  %3 = load i32, ptr %0, align 8, !tbaa !5
  %4 = icmp eq i32 %3, 0
  br i1 %4, label %5, label %17

5:                                                ; preds = %2
  %6 = fcmp olt double %1, 0.000000e+00
  %7 = tail call double @llvm.floor.f64(double %1)
  %8 = fcmp une double %7, %1
  %9 = and i1 %6, %8
  br i1 %9, label %10, label %15

10:                                               ; preds = %5
  %11 = tail call double @tgamma(double noundef %1) #14, !tbaa !14
  %12 = bitcast double %11 to i64
  %13 = icmp slt i64 %12, 0
  br i1 %13, label %14, label %15

14:                                               ; preds = %10
  store i32 4, ptr %0, align 8, !tbaa !5
  br label %17

15:                                               ; preds = %10, %5
  %16 = tail call double @lgamma(double noundef %1) #14
  br label %17

17:                                               ; preds = %2, %15, %14
  %18 = phi double [ 0.000000e+00, %14 ], [ %16, %15 ], [ 0.000000e+00, %2 ]
  ret double %18
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare double @llvm.floor.f64(double) #5

; Function Attrs: mustprogress nocallback nofree nounwind willreturn memory(errnomem: write)
declare double @tgamma(double noundef) local_unnamed_addr #4

; Function Attrs: nounwind
declare double @lgamma(double noundef) local_unnamed_addr #11

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare i64 @llvm.smax.i64(i64, i64) #12

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare i64 @llvm.smin.i64(i64, i64) #12

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare double @llvm.log.f64(double) #12

attributes #0 = { mustprogress uwtable "min-legal-vector-width"="0" "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { mustprogress nocallback nofree nosync nounwind willreturn memory(argmem: readwrite) }
attributes #2 = { mustprogress nocallback nofree nounwind willreturn memory(argmem: write) }
attributes #3 = { "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #4 = { mustprogress nocallback nofree nounwind willreturn memory(errnomem: write) "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #5 = { mustprogress nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #6 = { mustprogress nounwind uwtable "min-legal-vector-width"="0" "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #7 = { mustprogress nocallback nofree nounwind willreturn memory(argmem: readwrite) }
attributes #8 = { mustprogress nofree nounwind willreturn allockind("alloc,uninitialized") allocsize(0) memory(inaccessiblemem: readwrite) "alloc-family"="malloc" "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #9 = { mustprogress nounwind willreturn allockind("free") memory(argmem: readwrite, inaccessiblemem: readwrite) "alloc-family"="malloc" "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #10 = { inlinehint mustprogress nounwind uwtable "min-legal-vector-width"="0" "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #11 = { nounwind "no-builtin-fmax" "no-builtin-fmin" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #12 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #13 = { nounwind }
attributes #14 = { nounwind "no-builtin-fmax" "no-builtin-fmin" }
attributes #15 = { "no-builtin-fmax" "no-builtin-fmin" }
attributes #16 = { nounwind allocsize(0) "no-builtin-fmax" "no-builtin-fmin" }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{!"Ubuntu clang version 21.1.8 (6ubuntu1)"}
!5 = !{!6, !7, i64 0}
!6 = !{!"_ZTSN6rk_cpp7contextE", !7, i64 0, !10, i64 8}
!7 = !{!"int", !8, i64 0}
!8 = !{!"omnipotent char", !9, i64 0}
!9 = !{!"Simple C++ TBAA"}
!10 = !{!"p1 _ZTSN6rk_cpp5ownerE", !11, i64 0}
!11 = !{!"any pointer", !8, i64 0}
!12 = !{!13, !13, i64 0}
!13 = !{!"double", !8, i64 0}
!14 = !{!7, !7, i64 0}
!15 = distinct !{!15, !16}
!16 = !{!"llvm.loop.unroll.disable"}
!17 = distinct !{!17, !16}
!18 = distinct !{!18, !16}
!19 = distinct !{!19, !16}
!20 = distinct !{!20, !16}
!21 = distinct !{!21, !16}
!22 = distinct !{!22, !16}
!23 = distinct !{!23, !16}
!24 = distinct !{!24, !16}
!25 = distinct !{!25, !16}
!26 = distinct !{!26, !16}
!27 = !{!28, !28, i64 0}
!28 = !{!"long", !8, i64 0}
!29 = distinct !{!29, !16}
!30 = distinct !{!30, !16}
!31 = distinct !{!31, !16}
!32 = distinct !{!32, !16}
!33 = distinct !{!33, !16}
!34 = distinct !{!34, !16}
!35 = distinct !{!35, !16}
!36 = distinct !{!36, !16}
!37 = distinct !{!37, !16}
!38 = !{!39, !28, i64 8}
!39 = !{!"_ZTSN6rk_cpp5rangeE", !28, i64 0, !28, i64 8}
!40 = !{!39, !28, i64 0}
!41 = distinct !{!41, !42, !16}
!42 = !{!"llvm.loop.mustprogress"}
!43 = distinct !{!43, !42, !16}
!44 = !{!45}
!45 = distinct !{!45, !46, !"_ZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE38_clEvENKUlvE_clEv: argument 0"}
!46 = distinct !{!46, !"_ZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE38_clEvENKUlvE_clEv"}
!47 = distinct !{!47, !16}
!48 = distinct !{!48, !16}
!49 = distinct !{!49, !16}
!50 = distinct !{!50, !16}
!51 = distinct !{!51, !16}
!52 = distinct !{!52, !16}
!53 = !{!54}
!54 = distinct !{!54, !55, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE1_clEvENKUlvE_clEv: argument 0"}
!55 = distinct !{!55, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE1_clEvENKUlvE_clEv"}
!56 = !{!57, !59}
!57 = distinct !{!57, !58, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE2_clEv: argument 0"}
!58 = distinct !{!58, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE2_clEv"}
!59 = distinct !{!59, !60, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEv: argument 0"}
!60 = distinct !{!60, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEv"}
!61 = !{!59}
!62 = !{!63}
!63 = distinct !{!63, !64, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE1_clEvENKUlvE_clEv: argument 0"}
!64 = distinct !{!64, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE1_clEvENKUlvE_clEv"}
!65 = !{!66}
!66 = distinct !{!66, !67, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE2_clEvENKUlvE2_clEv: argument 0"}
!67 = distinct !{!67, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE2_clEvENKUlvE2_clEv"}
!68 = !{!69}
!69 = distinct !{!69, !70, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE4_clEvENKUlvE0_clEvENKUlvE_clEv: argument 0"}
!70 = distinct !{!70, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE57_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE4_clEvENKUlvE0_clEvENKUlvE_clEv"}
!71 = distinct !{!71, !16}
!72 = distinct !{!72, !16}
!73 = !{!6, !10, i64 8}
!74 = !{!75, !10, i64 8}
!75 = !{!"_ZTSN6rk_cpp5ownerE", !11, i64 0, !10, i64 8}
!76 = !{!75, !11, i64 0}
!77 = distinct !{!77, !42, !16}
!78 = distinct !{!78, !42, !16}
!79 = distinct !{!79, !42, !16}
