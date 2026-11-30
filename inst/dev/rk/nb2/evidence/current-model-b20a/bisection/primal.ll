; ModuleID = '/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a-old/out/enzyme-wrapper.cpp'
source_filename = "/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a-old/out/enzyme-wrapper.cpp"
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
  br i1 %46, label %1692, label %47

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
  br label %1680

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
  br label %1680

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
  br label %1680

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
  br label %1680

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
  br label %1680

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
  br label %1680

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
  br label %1680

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
  br label %1680

115:                                              ; preds = %103
  br i1 %112, label %116, label %148

116:                                              ; preds = %115
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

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
  br label %1680

129:                                              ; preds = %117
  %130 = fsub double %35, %34
  %131 = fcmp olt double %130, 0.000000e+00
  br i1 %131, label %132, label %133

132:                                              ; preds = %129
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1680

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
  br label %1680

156:                                              ; preds = %140
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1680

157:                                              ; preds = %144, %148
  %158 = phi double [ %152, %148 ], [ %125, %144 ]
  %159 = phi double [ %151, %148 ], [ %147, %144 ]
  %160 = fadd double %34, %158
  %161 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %98, double noundef 0.000000e+00) #15
  %162 = extractvalue { ptr, i64 } %161, 0
  %163 = extractvalue { ptr, i64 } %161, 1
  %164 = load i32, ptr %45, align 8, !tbaa !5
  %165 = icmp eq i32 %164, 0
  br i1 %165, label %170, label %1680

166:                                              ; preds = %89
  %167 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %168 = load i32, ptr %45, align 8, !tbaa !5
  %169 = icmp eq i32 %168, 0
  br i1 %169, label %209, label %1680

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
  br label %1680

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
  br label %1680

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
  br i1 %208, label %213, label %1680

209:                                              ; preds = %166
  %210 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %211 = load i32, ptr %45, align 8, !tbaa !5
  %212 = icmp eq i32 %211, 0
  br i1 %212, label %290, label %1680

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
  br label %1680

223:                                              ; preds = %219
  %224 = call double @sqrt(double noundef %220) #14, !tbaa !14
  %225 = load i32, ptr %45, align 8, !tbaa !5
  %226 = icmp eq i32 %225, 0
  br i1 %226, label %227, label %1680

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
  br i1 %243, label %244, label %1680

244:                                              ; preds = %236
  %245 = icmp sgt i64 %237, %206
  br i1 %245, label %246, label %247

246:                                              ; preds = %244
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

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
  br label %1680

257:                                              ; preds = %253
  %258 = call double @pow(double noundef %254, double noundef 1.500000e+00) #14, !tbaa !14
  %259 = load i32, ptr %45, align 8, !tbaa !5
  %260 = icmp eq i32 %259, 0
  br i1 %260, label %261, label %1680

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
  br label %1680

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
  %286 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %98, double noundef 0.000000e+00) #15
  %287 = extractvalue { ptr, i64 } %286, 1
  %288 = load i32, ptr %45, align 8, !tbaa !5
  %289 = icmp eq i32 %288, 0
  br i1 %289, label %294, label %1680

290:                                              ; preds = %209
  %291 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef 0, double noundef 0.000000e+00) #15
  %292 = load i32, ptr %45, align 8, !tbaa !5
  %293 = icmp eq i32 %292, 0
  br i1 %293, label %371, label %1680

294:                                              ; preds = %285
  %295 = extractvalue { ptr, i64 } %286, 0
  %296 = icmp slt i64 %98, 1
  %297 = getelementptr i8, ptr %162, i64 -8
  %298 = getelementptr i8, ptr %295, i64 -8
  br i1 %296, label %365, label %299

299:                                              ; preds = %294
  %300 = icmp sgt i64 %25, 0
  %301 = getelementptr i8, ptr %205, i64 -8
  %302 = getelementptr i8, ptr %0, i64 -8
  %303 = fmul double %26, 2.000000e+00
  %304 = fdiv double 0x400921FB54442D18, %303
  %305 = fcmp olt double %26, 0.000000e+00
  %306 = add nuw i64 %92, 2
  br label %307

307:                                              ; preds = %360, %299
  %308 = phi i64 [ 1, %299 ], [ %364, %360 ]
  br i1 %300, label %309, label %356

309:                                              ; preds = %307
  %310 = icmp sgt i64 %308, %163
  %311 = getelementptr double, ptr %297, i64 %308
  br label %312

312:                                              ; preds = %345, %309
  %313 = phi double [ 0.000000e+00, %309 ], [ %352, %345 ]
  %314 = phi i64 [ 1, %309 ], [ %355, %345 ]
  br i1 %310, label %315, label %316

315:                                              ; preds = %312
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

316:                                              ; preds = %312
  %317 = load double, ptr %311, align 8, !tbaa !12
  %318 = fadd double %26, %317
  %319 = fmul double %304, %318
  %320 = uitofp nneg i64 %314 to double
  %321 = fmul double %319, %320
  %322 = call double @llvm.fabs.f64(double %321)
  %323 = fcmp oeq double %322, 0x7FF0000000000000
  br i1 %323, label %324, label %325

324:                                              ; preds = %316
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1680

325:                                              ; preds = %316
  %326 = call double @sin(double noundef %321) #14, !tbaa !14
  %327 = load i32, ptr %45, align 8, !tbaa !5
  %328 = icmp eq i32 %327, 0
  br i1 %328, label %329, label %1680

329:                                              ; preds = %325
  br i1 %305, label %330, label %331

330:                                              ; preds = %329
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1680

331:                                              ; preds = %329
  %332 = call double @sqrt(double noundef %26) #14, !tbaa !14
  %333 = load i32, ptr %45, align 8, !tbaa !5
  %334 = icmp eq i32 %333, 0
  br i1 %334, label %335, label %1680

335:                                              ; preds = %331
  %336 = fdiv double %326, %332
  %337 = icmp sgt i64 %314, %206
  br i1 %337, label %338, label %339

338:                                              ; preds = %335
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

339:                                              ; preds = %335
  %340 = add i64 %306, %314
  %341 = icmp slt i64 %340, 1
  %342 = icmp sgt i64 %340, %1
  %343 = or i1 %341, %342
  br i1 %343, label %344, label %345

344:                                              ; preds = %339
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

345:                                              ; preds = %339
  %346 = getelementptr double, ptr %301, i64 %314
  %347 = load double, ptr %346, align 8, !tbaa !12
  %348 = fmul double %336, %347
  %349 = getelementptr double, ptr %302, i64 %340
  %350 = load double, ptr %349, align 8, !tbaa !12
  %351 = fmul double %348, %350
  %352 = fadd double %313, %351
  %353 = icmp ne i64 %314, %25
  %354 = zext i1 %353 to i64
  %355 = add nuw nsw i64 %314, %354
  br i1 %353, label %312, label %356, !llvm.loop !20

356:                                              ; preds = %345, %307
  %357 = phi double [ 0.000000e+00, %307 ], [ %352, %345 ]
  %358 = icmp sgt i64 %308, %287
  br i1 %358, label %359, label %360

359:                                              ; preds = %356
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

360:                                              ; preds = %356
  %361 = getelementptr double, ptr %298, i64 %308
  store double %357, ptr %361, align 8, !tbaa !12
  %362 = icmp ne i64 %308, %98
  %363 = zext i1 %362 to i64
  %364 = add nuw nsw i64 %308, %363
  br i1 %362, label %307, label %365, !llvm.loop !21

365:                                              ; preds = %360, %294
  %366 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %367 = extractvalue { ptr, i64 } %366, 0
  %368 = extractvalue { ptr, i64 } %366, 1
  %369 = load i32, ptr %45, align 8, !tbaa !5
  %370 = icmp eq i32 %369, 0
  br i1 %370, label %377, label %1680

371:                                              ; preds = %290
  %372 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %373 = extractvalue { ptr, i64 } %372, 0
  %374 = extractvalue { ptr, i64 } %372, 1
  %375 = load i32, ptr %45, align 8, !tbaa !5
  %376 = icmp eq i32 %375, 0
  br i1 %376, label %422, label %1680

377:                                              ; preds = %365
  %378 = getelementptr i8, ptr %367, i64 -8
  br i1 %33, label %379, label %397

379:                                              ; preds = %377
  %380 = icmp slt i64 %8, 1
  br i1 %380, label %422, label %381

381:                                              ; preds = %379, %390
  %382 = phi i64 [ %396, %390 ], [ 1, %379 ]
  %383 = call i64 @llvm.smin.i64(i64 %98, i64 %382)
  %384 = icmp slt i64 %383, 1
  %385 = icmp sgt i64 %383, %287
  %386 = select i1 %384, i1 true, i1 %385
  %387 = icmp sgt i64 %382, %368
  %388 = select i1 %386, i1 true, i1 %387
  br i1 %388, label %389, label %390

389:                                              ; preds = %381
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

390:                                              ; preds = %381
  %391 = getelementptr double, ptr %298, i64 %383
  %392 = load double, ptr %391, align 8, !tbaa !12
  %393 = getelementptr double, ptr %378, i64 %382
  store double %392, ptr %393, align 8, !tbaa !12
  %394 = icmp ne i64 %382, %8
  %395 = zext i1 %394 to i64
  %396 = add nuw nsw i64 %382, %395
  br i1 %394, label %381, label %422, !llvm.loop !22

397:                                              ; preds = %377
  %398 = icmp slt i64 %8, 2
  br i1 %398, label %422, label %399

399:                                              ; preds = %397, %417
  %400 = phi double [ %414, %417 ], [ 0.000000e+00, %397 ]
  %401 = phi i64 [ %421, %417 ], [ 2, %397 ]
  %402 = add nsw i64 %401, -1
  %403 = icmp sgt i64 %402, %98
  br i1 %403, label %413, label %404

404:                                              ; preds = %399
  %405 = icmp samesign ult i64 %401, 2
  %406 = icmp sgt i64 %402, %287
  %407 = select i1 %405, i1 true, i1 %406
  br i1 %407, label %408, label %409

408:                                              ; preds = %404
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

409:                                              ; preds = %404
  %410 = getelementptr double, ptr %298, i64 %402
  %411 = load double, ptr %410, align 8, !tbaa !12
  %412 = fadd double %400, %411
  br label %413

413:                                              ; preds = %409, %399
  %414 = phi double [ %412, %409 ], [ %400, %399 ]
  %415 = icmp sgt i64 %401, %368
  br i1 %415, label %416, label %417

416:                                              ; preds = %413
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

417:                                              ; preds = %413
  %418 = getelementptr double, ptr %378, i64 %401
  store double %414, ptr %418, align 8, !tbaa !12
  %419 = icmp ne i64 %401, %8
  %420 = zext i1 %419 to i64
  %421 = add nuw nsw i64 %401, %420
  br i1 %419, label %399, label %422, !llvm.loop !23

422:                                              ; preds = %417, %390, %397, %379, %371
  %423 = phi double [ 0.000000e+00, %371 ], [ %159, %379 ], [ %159, %397 ], [ %159, %390 ], [ %159, %417 ]
  %424 = phi double [ 1.000000e+00, %371 ], [ %160, %379 ], [ %160, %397 ], [ %160, %390 ], [ %160, %417 ]
  %425 = phi double [ 0.000000e+00, %371 ], [ %106, %379 ], [ %106, %397 ], [ %106, %390 ], [ %106, %417 ]
  %426 = phi i64 [ %374, %371 ], [ %368, %379 ], [ %368, %397 ], [ %368, %390 ], [ %368, %417 ]
  %427 = phi ptr [ %373, %371 ], [ %367, %379 ], [ %367, %397 ], [ %367, %390 ], [ %367, %417 ]
  %428 = add i64 %17, 1
  %429 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %428, double noundef 0.000000e+00) #15
  %430 = extractvalue { ptr, i64 } %429, 0
  %431 = extractvalue { ptr, i64 } %429, 1
  %432 = load i32, ptr %45, align 8, !tbaa !5
  %433 = icmp eq i32 %432, 0
  br i1 %433, label %434, label %1680

434:                                              ; preds = %422
  %435 = icmp slt i64 %17, 1
  %436 = getelementptr i8, ptr %430, i64 -8
  %437 = getelementptr i8, ptr %0, i64 -8
  br i1 %435, label %487, label %438

438:                                              ; preds = %434, %453
  %439 = phi i64 [ %460, %453 ], [ 1, %434 ]
  %440 = icmp sgt i64 %439, %431
  br i1 %440, label %441, label %442

441:                                              ; preds = %438
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

442:                                              ; preds = %438
  %443 = getelementptr double, ptr %436, i64 %439
  %444 = load double, ptr %443, align 8, !tbaa !12
  %445 = add nuw i64 %439, 3
  %446 = icmp slt i64 %445, 1
  %447 = icmp sgt i64 %445, %1
  %448 = or i1 %446, %447
  br i1 %448, label %449, label %450

449:                                              ; preds = %442
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

450:                                              ; preds = %442
  %451 = icmp slt i64 %439, %431
  br i1 %451, label %453, label %452

452:                                              ; preds = %450
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

453:                                              ; preds = %450
  %454 = getelementptr double, ptr %437, i64 %445
  %455 = load double, ptr %454, align 8, !tbaa !12
  %456 = fadd double %444, %455
  %457 = getelementptr double, ptr %430, i64 %439
  store double %456, ptr %457, align 8, !tbaa !12
  %458 = icmp ne i64 %439, %17
  %459 = zext i1 %458 to i64
  %460 = add nuw nsw i64 %439, %459
  br i1 %458, label %438, label %461, !llvm.loop !24

461:                                              ; preds = %453
  %462 = icmp slt i64 %20, 1
  %463 = getelementptr i8, ptr %18, i64 -8
  br i1 %462, label %483, label %464

464:                                              ; preds = %461, %476
  %465 = phi double [ %479, %476 ], [ 0.000000e+00, %461 ]
  %466 = phi i64 [ %482, %476 ], [ 1, %461 ]
  %467 = icmp sgt i64 %466, %19
  br i1 %467, label %468, label %469

468:                                              ; preds = %464
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

469:                                              ; preds = %464
  %470 = getelementptr i64, ptr %463, i64 %466
  %471 = load i64, ptr %470, align 8, !tbaa !25
  %472 = icmp slt i64 %471, 1
  %473 = icmp sgt i64 %471, %431
  %474 = select i1 %472, i1 true, i1 %473
  br i1 %474, label %475, label %476

475:                                              ; preds = %469
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

476:                                              ; preds = %469
  %477 = getelementptr double, ptr %436, i64 %471
  %478 = load double, ptr %477, align 8, !tbaa !12
  %479 = fadd double %465, %478
  %480 = icmp ne i64 %466, %20
  %481 = zext i1 %480 to i64
  %482 = add nuw nsw i64 %466, %481
  br i1 %480, label %464, label %483, !llvm.loop !27

483:                                              ; preds = %476, %461
  %484 = phi double [ 0.000000e+00, %461 ], [ %479, %476 ]
  %485 = sitofp i64 %20 to double
  %486 = fdiv double %484, %485
  br label %487

487:                                              ; preds = %434, %483
  %488 = phi double [ %486, %483 ], [ 0.000000e+00, %434 ]
  br i1 %33, label %509, label %489

489:                                              ; preds = %487
  %490 = icmp slt i64 %20, 1
  %491 = getelementptr i8, ptr %427, i64 -8
  br i1 %490, label %504, label %492

492:                                              ; preds = %489, %497
  %493 = phi double [ %500, %497 ], [ 0.000000e+00, %489 ]
  %494 = phi i64 [ %503, %497 ], [ 1, %489 ]
  %495 = icmp sgt i64 %494, %426
  br i1 %495, label %496, label %497

496:                                              ; preds = %492
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

497:                                              ; preds = %492
  %498 = getelementptr double, ptr %491, i64 %494
  %499 = load double, ptr %498, align 8, !tbaa !12
  %500 = fadd double %493, %499
  %501 = icmp ne i64 %494, %20
  %502 = zext i1 %501 to i64
  %503 = add nuw nsw i64 %494, %502
  br i1 %501, label %492, label %504, !llvm.loop !28

504:                                              ; preds = %497, %489
  %505 = phi double [ 0.000000e+00, %489 ], [ %500, %497 ]
  %506 = sitofp i64 %20 to double
  %507 = fdiv double %505, %506
  %508 = fadd double %488, %507
  br label %509

509:                                              ; preds = %487, %504
  %510 = phi double [ %488, %487 ], [ %508, %504 ]
  %511 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %512 = extractvalue { ptr, i64 } %511, 0
  %513 = extractvalue { ptr, i64 } %511, 1
  %514 = load i32, ptr %45, align 8, !tbaa !5
  %515 = icmp eq i32 %514, 0
  br i1 %515, label %516, label %1680

516:                                              ; preds = %509
  %517 = icmp sgt i64 %8, 0
  %518 = getelementptr i8, ptr %18, i64 -8
  %519 = getelementptr i8, ptr %427, i64 -8
  %520 = getelementptr i8, ptr %512, i64 -8
  br i1 %517, label %521, label %554

521:                                              ; preds = %516
  %522 = icmp eq i64 %1, 0
  br i1 %522, label %528, label %523

523:                                              ; preds = %521, %545
  %524 = phi i64 [ %553, %545 ], [ 1, %521 ]
  %525 = load double, ptr %0, align 8, !tbaa !12
  %526 = fsub double %525, %510
  %527 = icmp sgt i64 %524, %19
  br i1 %527, label %529, label %530

528:                                              ; preds = %521
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

529:                                              ; preds = %523
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

530:                                              ; preds = %523
  %531 = getelementptr i64, ptr %518, i64 %524
  %532 = load i64, ptr %531, align 8, !tbaa !25
  %533 = icmp slt i64 %532, 1
  %534 = icmp sgt i64 %532, %431
  %535 = select i1 %533, i1 true, i1 %534
  br i1 %535, label %536, label %537

536:                                              ; preds = %530
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

537:                                              ; preds = %530
  %538 = getelementptr double, ptr %436, i64 %532
  %539 = load double, ptr %538, align 8, !tbaa !12
  %540 = icmp sgt i64 %524, %426
  br i1 %540, label %541, label %542

541:                                              ; preds = %537
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

542:                                              ; preds = %537
  %543 = icmp sgt i64 %524, %513
  br i1 %543, label %544, label %545

544:                                              ; preds = %542
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

545:                                              ; preds = %542
  %546 = fadd double %526, %539
  %547 = getelementptr double, ptr %519, i64 %524
  %548 = load double, ptr %547, align 8, !tbaa !12
  %549 = fadd double %546, %548
  %550 = getelementptr double, ptr %520, i64 %524
  store double %549, ptr %550, align 8, !tbaa !12
  %551 = icmp ne i64 %524, %8
  %552 = zext i1 %551 to i64
  %553 = add nuw nsw i64 %524, %552
  br i1 %551, label %523, label %554, !llvm.loop !29

554:                                              ; preds = %545, %516
  %555 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %556 = extractvalue { ptr, i64 } %555, 0
  %557 = extractvalue { ptr, i64 } %555, 1
  %558 = load i32, ptr %45, align 8, !tbaa !5
  %559 = icmp eq i32 %558, 0
  br i1 %559, label %560, label %1680

560:                                              ; preds = %554
  %561 = icmp sgt i64 %8, 0
  %562 = getelementptr i8, ptr %512, i64 -8
  %563 = getelementptr i8, ptr %556, i64 -8
  br i1 %561, label %564, label %582

564:                                              ; preds = %560, %577
  %565 = phi i64 [ %581, %577 ], [ 1, %560 ]
  %566 = icmp sgt i64 %565, %513
  br i1 %566, label %567, label %568

567:                                              ; preds = %564
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

568:                                              ; preds = %564
  %569 = getelementptr double, ptr %562, i64 %565
  %570 = load double, ptr %569, align 8, !tbaa !12
  %571 = call double @exp(double noundef %570) #14, !tbaa !14
  %572 = load i32, ptr %45, align 8, !tbaa !5
  %573 = icmp eq i32 %572, 0
  br i1 %573, label %574, label %1680

574:                                              ; preds = %568
  %575 = icmp sgt i64 %565, %557
  br i1 %575, label %576, label %577

576:                                              ; preds = %574
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

577:                                              ; preds = %574
  %578 = getelementptr double, ptr %563, i64 %565
  store double %571, ptr %578, align 8, !tbaa !12
  %579 = icmp ne i64 %565, %8
  %580 = zext i1 %579 to i64
  %581 = add nuw nsw i64 %565, %580
  br i1 %579, label %564, label %582, !llvm.loop !30

582:                                              ; preds = %577, %560
  %583 = icmp slt i64 %557, 1
  br i1 %583, label %584, label %585

584:                                              ; preds = %582
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

585:                                              ; preds = %582
  %586 = load double, ptr %556, align 8, !tbaa !12
  %587 = icmp sgt i64 %7, 1
  %588 = getelementptr i8, ptr %6, i64 -8
  br i1 %587, label %589, label %607

589:                                              ; preds = %585, %594
  %590 = phi double [ %597, %594 ], [ 0.000000e+00, %585 ]
  %591 = phi i64 [ %600, %594 ], [ 2, %585 ]
  %592 = icmp sgt i64 %591, %7
  br i1 %592, label %593, label %594

593:                                              ; preds = %589
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

594:                                              ; preds = %589
  %595 = getelementptr double, ptr %588, i64 %591
  %596 = load double, ptr %595, align 8, !tbaa !12
  %597 = fadd double %590, %596
  %598 = icmp ne i64 %591, %7
  %599 = zext i1 %598 to i64
  %600 = add nuw nsw i64 %591, %599
  br i1 %598, label %589, label %601, !llvm.loop !31

601:                                              ; preds = %594
  %602 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %7, double noundef 0.000000e+00) #15
  %603 = extractvalue { ptr, i64 } %602, 0
  %604 = extractvalue { ptr, i64 } %602, 1
  %605 = load i32, ptr %45, align 8, !tbaa !5
  %606 = icmp eq i32 %605, 0
  br i1 %606, label %613, label %1680

607:                                              ; preds = %585
  %608 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %7, double noundef 0.000000e+00) #15
  %609 = extractvalue { ptr, i64 } %608, 0
  %610 = extractvalue { ptr, i64 } %608, 1
  %611 = load i32, ptr %45, align 8, !tbaa !5
  %612 = icmp eq i32 %611, 0
  br i1 %612, label %632, label %1680

613:                                              ; preds = %601, %624
  %614 = phi i64 [ %631, %624 ], [ 2, %601 ]
  %615 = icmp sgt i64 %614, %7
  br i1 %615, label %616, label %617

616:                                              ; preds = %613
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

617:                                              ; preds = %613
  %618 = sub nsw i64 %7, %614
  %619 = add nuw i64 %618, 1
  %620 = icmp ugt i64 %618, 9223372036854775806
  %621 = icmp sgt i64 %619, %604
  %622 = select i1 %620, i1 true, i1 %621
  br i1 %622, label %623, label %624

623:                                              ; preds = %617
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

624:                                              ; preds = %617
  %625 = getelementptr double, ptr %588, i64 %614
  %626 = load double, ptr %625, align 8, !tbaa !12
  %627 = fdiv double %626, %597
  %628 = getelementptr double, ptr %603, i64 %618
  store double %627, ptr %628, align 8, !tbaa !12
  %629 = icmp ne i64 %614, %7
  %630 = zext i1 %629 to i64
  %631 = add nuw nsw i64 %614, %630
  br i1 %629, label %613, label %632, !llvm.loop !32

632:                                              ; preds = %624, %607
  %633 = phi ptr [ %609, %607 ], [ %603, %624 ]
  %634 = phi i64 [ %610, %607 ], [ %604, %624 ]
  %635 = add i64 %634, -1
  %636 = getelementptr i8, ptr %633, i64 -8
  %637 = icmp sgt i64 %635, -1
  br i1 %637, label %638, label %655

638:                                              ; preds = %632, %646
  %639 = phi double [ %651, %646 ], [ 0.000000e+00, %632 ]
  %640 = phi i64 [ %654, %646 ], [ 0, %632 ]
  %641 = sub i64 %634, %640
  %642 = icmp slt i64 %641, 1
  %643 = icmp sgt i64 %641, %634
  %644 = or i1 %642, %643
  br i1 %644, label %645, label %646

645:                                              ; preds = %638
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

646:                                              ; preds = %638
  %647 = getelementptr double, ptr %636, i64 %641
  %648 = load double, ptr %647, align 8, !tbaa !12
  %649 = uitofp nneg i64 %640 to double
  %650 = fmul double %648, %649
  %651 = fadd double %639, %650
  %652 = icmp ne i64 %640, %635
  %653 = zext i1 %652 to i64
  %654 = add nuw nsw i64 %640, %653
  br i1 %652, label %638, label %655, !llvm.loop !33

655:                                              ; preds = %646, %632
  %656 = phi double [ 0.000000e+00, %632 ], [ %651, %646 ]
  %657 = fadd double %586, -1.000000e+00
  %658 = fmul double %586, %656
  %659 = fdiv double %657, %658
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %43) #13
  store double %659, ptr %43, align 8, !tbaa !12
  %660 = getelementptr inbounds nuw i8, ptr %43, i64 8
  store double -1.000000e+00, ptr %660, align 8, !tbaa !12
  %661 = call noundef double @_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E(ptr nonnull %43, i64 2) #15
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %43) #13
  %662 = load i32, ptr %45, align 8, !tbaa !5
  %663 = icmp eq i32 %662, 0
  br i1 %663, label %664, label %1680

664:                                              ; preds = %655
  %665 = fadd double %14, 1.000000e+00
  %666 = icmp sgt i64 %15, 0
  %667 = call double @llvm.fabs.f64(double %665)
  %668 = fcmp ogt double %667, %14
  %669 = and i1 %666, %668
  br i1 %669, label %670, label %715

670:                                              ; preds = %664
  %671 = fneg double %586
  br label %685

672:                                              ; preds = %707, %685
  %673 = phi double [ 0.000000e+00, %685 ], [ %710, %707 ]
  %674 = phi double [ 0.000000e+00, %685 ], [ %711, %707 ]
  %675 = fmul double %586, %674
  %676 = fadd double %675, -1.000000e+00
  %677 = fmul double %673, %671
  %678 = fdiv double %676, %677
  %679 = fsub double %686, %678
  %680 = add nuw nsw i64 %687, 1
  %681 = icmp slt i64 %680, %15
  %682 = call double @llvm.fabs.f64(double %678)
  %683 = fcmp ogt double %682, %14
  %684 = select i1 %681, i1 %683, i1 false
  br i1 %684, label %685, label %715

685:                                              ; preds = %670, %672
  %686 = phi double [ %661, %670 ], [ %679, %672 ]
  %687 = phi i64 [ 0, %670 ], [ %680, %672 ]
  br i1 %637, label %688, label %672

688:                                              ; preds = %685
  %689 = fneg double %686
  br label %690

690:                                              ; preds = %707, %688
  %691 = phi double [ 0.000000e+00, %688 ], [ %711, %707 ]
  %692 = phi double [ 0.000000e+00, %688 ], [ %710, %707 ]
  %693 = phi i64 [ 0, %688 ], [ %714, %707 ]
  %694 = sub i64 %634, %693
  %695 = icmp slt i64 %694, 1
  %696 = icmp sgt i64 %694, %634
  %697 = or i1 %695, %696
  br i1 %697, label %698, label %699

698:                                              ; preds = %690
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

699:                                              ; preds = %690
  %700 = getelementptr double, ptr %636, i64 %694
  %701 = load double, ptr %700, align 8, !tbaa !12
  %702 = uitofp nneg i64 %693 to double
  %703 = fmul double %689, %702
  %704 = call double @exp(double noundef %703) #14, !tbaa !14
  %705 = load i32, ptr %45, align 8, !tbaa !5
  %706 = icmp eq i32 %705, 0
  br i1 %706, label %707, label %1680

707:                                              ; preds = %699
  %708 = fmul double %701, %704
  %709 = fmul double %708, %702
  %710 = fadd double %692, %709
  %711 = fadd double %691, %708
  %712 = icmp ne i64 %693, %635
  %713 = zext i1 %712 to i64
  %714 = add nuw nsw i64 %693, %713
  br i1 %712, label %690, label %672, !llvm.loop !34

715:                                              ; preds = %672, %664
  %716 = phi double [ %661, %664 ], [ %679, %672 ]
  %717 = call i64 @llvm.smin.i64(i64 %13, i64 %3)
  %718 = icmp slt i64 %717, 1
  %719 = getelementptr i8, ptr %2, i64 -8
  br i1 %718, label %733, label %720

720:                                              ; preds = %715, %725
  %721 = phi i64 [ %732, %725 ], [ 1, %715 ]
  %722 = phi double [ %729, %725 ], [ 0.000000e+00, %715 ]
  %723 = icmp sgt i64 %721, %3
  br i1 %723, label %724, label %725

724:                                              ; preds = %720
  store i32 3, ptr %45, align 8, !tbaa !5
  br label %1680

725:                                              ; preds = %720
  %726 = getelementptr i64, ptr %719, i64 %721
  %727 = load i64, ptr %726, align 8, !tbaa !25
  %728 = sitofp i64 %727 to double
  %729 = fadd double %722, %728
  %730 = icmp ne i64 %721, %717
  %731 = zext i1 %730 to i64
  %732 = add nuw nsw i64 %721, %731
  br i1 %730, label %720, label %733, !llvm.loop !35

733:                                              ; preds = %725, %715
  %734 = phi double [ 0.000000e+00, %715 ], [ %729, %725 ]
  %735 = icmp eq i64 %717, 0
  br i1 %735, label %750, label %736

736:                                              ; preds = %733
  %737 = sitofp i64 %717 to double
  %738 = fdiv double %734, %737
  %739 = fcmp olt double %738, 0.000000e+00
  br i1 %739, label %740, label %741

740:                                              ; preds = %736
  store i32 4, ptr %45, align 8, !tbaa !5
  br label %1680

741:                                              ; preds = %736
  %742 = call double @log(double noundef %738) #14, !tbaa !14
  %743 = load i32, ptr %45, align 8, !tbaa !5
  %744 = icmp eq i32 %743, 0
  br i1 %744, label %745, label %1680

745:                                              ; preds = %741
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %41) #13
  store double 0.000000e+00, ptr %41, align 8, !tbaa !12
  %746 = getelementptr inbounds nuw i8, ptr %41, i64 8
  store double %742, ptr %746, align 8, !tbaa !12
  %747 = call noundef double @_ZN6rk_cpp3maxIdEET_St16initializer_listIS1_E(ptr nonnull %41, i64 2) #15
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %41) #13
  %748 = load i32, ptr %45, align 8, !tbaa !5
  %749 = icmp eq i32 %748, 0
  br i1 %749, label %750, label %1680

750:                                              ; preds = %733, %745
  %751 = phi double [ %747, %745 ], [ 0.000000e+00, %733 ]
  call void @llvm.lifetime.start.p0(i64 16, ptr nonnull %44) #13
  %752 = add i64 %9, %8
  store i64 2, ptr %44, align 8
  %753 = getelementptr inbounds nuw i8, ptr %44, i64 8
  store i64 %752, ptr %753, align 8
  %754 = icmp slt i64 %1, 2
  br i1 %754, label %1669, label %755

755:                                              ; preds = %750
  %756 = getelementptr i8, ptr %0, i64 8
  %757 = load double, ptr %756, align 8, !tbaa !12
  %758 = sitofp i64 %9 to double
  %759 = fmul double %716, %758
  %760 = fsub double %757, %759
  %761 = call double @exp(double noundef %760) #14, !tbaa !14
  %762 = load i32, ptr %45, align 8, !tbaa !5
  %763 = icmp eq i32 %762, 0
  br i1 %763, label %764, label %1671

764:                                              ; preds = %755
  call void @llvm.lifetime.start.p0(i64 8, ptr nonnull %42) #13
  store double %761, ptr %42, align 8, !tbaa !12
  %765 = call { ptr, i64 } @_ZN6rk_cpp12array_valuesIdEENS_5arrayIT_EERNS_7contextESt16initializer_listIS2_E(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr nonnull %42, i64 1) #15
  %766 = extractvalue { ptr, i64 } %765, 0
  %767 = extractvalue { ptr, i64 } %765, 1
  call void @llvm.lifetime.end.p0(i64 8, ptr nonnull %42) #13
  %768 = load i32, ptr %45, align 8, !tbaa !5
  %769 = icmp eq i32 %768, 0
  br i1 %769, label %770, label %1671

770:                                              ; preds = %764
  %771 = load i64, ptr %753, align 8, !tbaa !36
  %772 = load i64, ptr %44, align 8, !tbaa !38
  %773 = icmp slt i64 %771, %772
  br i1 %773, label %779, label %774

774:                                              ; preds = %770
  %775 = sub i64 %771, %772
  %776 = icmp ugt i64 %775, 9223372036854775806
  br i1 %776, label %1669, label %777

777:                                              ; preds = %774
  %778 = add nuw nsw i64 %775, 1
  br label %779

779:                                              ; preds = %777, %770
  %780 = phi i64 [ %778, %777 ], [ 0, %770 ]
  %781 = or i64 %780, %767
  %782 = icmp slt i64 %781, 0
  %783 = sub nuw nsw i64 9223372036854775807, %767
  %784 = icmp samesign ugt i64 %780, %783
  %785 = select i1 %782, i1 true, i1 %784
  br i1 %785, label %786, label %787

786:                                              ; preds = %779
  store i32 8, ptr %45, align 8, !tbaa !5
  br label %789

787:                                              ; preds = %779
  %788 = add nuw nsw i64 %780, %767
  br label %789

789:                                              ; preds = %786, %787
  %790 = phi i64 [ 0, %786 ], [ %788, %787 ]
  %791 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %790, double noundef 0.000000e+00) #15
  %792 = extractvalue { ptr, i64 } %791, 1
  %793 = load i32, ptr %45, align 8, !tbaa !5
  %794 = icmp eq i32 %793, 0
  br i1 %794, label %795, label %1671

795:                                              ; preds = %789
  %796 = extractvalue { ptr, i64 } %791, 0
  %797 = getelementptr i8, ptr %766, i64 -8
  %798 = getelementptr i8, ptr %796, i64 -8
  %799 = icmp slt i64 %767, 1
  br i1 %799, label %812, label %800

800:                                              ; preds = %795
  %801 = call i64 @llvm.smax.i64(i64 %792, i64 0)
  %802 = add nuw i64 %801, 1
  br label %809

803:                                              ; preds = %809
  %804 = getelementptr double, ptr %797, i64 %810
  %805 = load double, ptr %804, align 8, !tbaa !12
  %806 = getelementptr double, ptr %798, i64 %810
  store double %805, ptr %806, align 8, !tbaa !12
  %807 = add nuw i64 %810, 1
  %808 = icmp eq i64 %810, %767
  br i1 %808, label %812, label %809, !llvm.loop !39

809:                                              ; preds = %800, %803
  %810 = phi i64 [ %807, %803 ], [ 1, %800 ]
  %811 = icmp eq i64 %810, %802
  br i1 %811, label %1669, label %803

812:                                              ; preds = %803, %795
  %813 = icmp slt i64 %780, 1
  br i1 %813, label %891, label %814

814:                                              ; preds = %812
  %815 = icmp slt i64 %792, 0
  br label %820

816:                                              ; preds = %885
  %817 = getelementptr double, ptr %798, i64 %887
  store double %886, ptr %817, align 8, !tbaa !12
  %818 = add nuw i64 %821, 1
  %819 = icmp eq i64 %821, %780
  br i1 %819, label %891, label %820, !llvm.loop !41

820:                                              ; preds = %816, %814
  %821 = phi i64 [ 1, %814 ], [ %818, %816 ]
  %822 = call noundef i64 @_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr noundef nonnull align 8 dereferenceable(16) %44, i64 noundef %821) #15, !noalias !42
  %823 = load i32, ptr %45, align 8, !tbaa !5
  %824 = icmp eq i32 %823, 0
  br i1 %824, label %825, label %1671

825:                                              ; preds = %820
  %826 = icmp sgt i64 %822, %9
  %827 = call noundef i64 @_ZN6rk_cpp3getERNS_7contextERKNS_5rangeEl(ptr noundef nonnull align 8 dereferenceable(16) %45, ptr noundef nonnull align 8 dereferenceable(16) %44, i64 noundef %821) #15, !noalias !42
  %828 = load i32, ptr %45, align 8, !tbaa !5
  %829 = icmp eq i32 %828, 0
  br i1 %826, label %837, label %830

830:                                              ; preds = %825
  br i1 %829, label %831, label %1671

831:                                              ; preds = %830
  br i1 %815, label %1669, label %832

832:                                              ; preds = %831
  %833 = add i64 %827, -1
  %834 = icmp slt i64 %833, 1
  %835 = icmp samesign ugt i64 %833, %792
  %836 = select i1 %834, i1 true, i1 %835
  br i1 %836, label %1669, label %876

837:                                              ; preds = %825
  br i1 %829, label %838, label %1671

838:                                              ; preds = %837
  br i1 %815, label %1669, label %839

839:                                              ; preds = %838
  %840 = sub i64 %827, %9
  %841 = icmp slt i64 %840, 1
  %842 = icmp sgt i64 %840, %557
  %843 = select i1 %841, i1 true, i1 %842
  br i1 %843, label %1669, label %844

844:                                              ; preds = %839
  %845 = getelementptr double, ptr %563, i64 %840
  %846 = load double, ptr %845, align 8, !tbaa !12, !noalias !42
  %847 = add i64 %827, -1
  %848 = call i64 @llvm.smin.i64(i64 %847, i64 %635)
  %849 = icmp slt i64 %848, 1
  br i1 %849, label %873, label %850

850:                                              ; preds = %844, %862
  %851 = phi double [ %868, %862 ], [ 0.000000e+00, %844 ]
  %852 = phi i64 [ %871, %862 ], [ 1, %844 ]
  %853 = sub i64 %827, %852
  %854 = icmp slt i64 %853, 1
  %855 = icmp sgt i64 %853, %792
  %856 = select i1 %854, i1 true, i1 %855
  br i1 %856, label %872, label %857

857:                                              ; preds = %850
  %858 = sub i64 %634, %852
  %859 = icmp slt i64 %858, 1
  %860 = icmp sgt i64 %858, %634
  %861 = or i1 %859, %860
  br i1 %861, label %872, label %862

862:                                              ; preds = %857
  %863 = getelementptr double, ptr %798, i64 %853
  %864 = load double, ptr %863, align 8, !tbaa !12, !noalias !42
  %865 = getelementptr double, ptr %636, i64 %858
  %866 = load double, ptr %865, align 8, !tbaa !12, !noalias !42
  %867 = fmul double %864, %866
  %868 = fadd double %851, %867
  %869 = icmp ne i64 %852, %848
  %870 = zext i1 %869 to i64
  %871 = add nuw nsw i64 %852, %870
  br i1 %869, label %850, label %873, !llvm.loop !45

872:                                              ; preds = %857, %850
  store i32 3, ptr %45, align 8, !tbaa !5, !noalias !42
  br label %1675

873:                                              ; preds = %862, %844
  %874 = phi double [ 0.000000e+00, %844 ], [ %868, %862 ]
  %875 = fmul double %846, %874
  br label %885

876:                                              ; preds = %832
  %877 = getelementptr double, ptr %798, i64 %833
  %878 = load double, ptr %877, align 8, !tbaa !12, !noalias !42
  %879 = call double @exp(double noundef %716) #14, !tbaa !14, !noalias !42
  %880 = load i32, ptr %45, align 8, !tbaa !5, !noalias !42
  %881 = icmp eq i32 %880, 0
  %882 = fmul double %878, %879
  %883 = select i1 %881, double %882, double 0.000000e+00
  %884 = icmp eq i32 %880, 0
  br i1 %884, label %885, label %1675

885:                                              ; preds = %873, %876
  %886 = phi double [ %875, %873 ], [ %883, %876 ]
  %887 = add nsw i64 %821, %767
  %888 = icmp slt i64 %887, 1
  %889 = icmp sgt i64 %887, %792
  %890 = select i1 %888, i1 true, i1 %889
  br i1 %890, label %1669, label %816

891:                                              ; preds = %816, %812
  %892 = load i32, ptr %45, align 8, !tbaa !5
  %893 = icmp eq i32 %892, 0
  br i1 %893, label %894, label %1671

894:                                              ; preds = %891
  %895 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %22, double noundef 0.000000e+00) #15
  %896 = extractvalue { ptr, i64 } %895, 0
  %897 = extractvalue { ptr, i64 } %895, 1
  %898 = load i32, ptr %45, align 8, !tbaa !5
  %899 = icmp eq i32 %898, 0
  br i1 %899, label %900, label %1671

900:                                              ; preds = %894
  %901 = icmp eq i64 %22, 0
  %902 = getelementptr i8, ptr %21, i64 -8
  br i1 %901, label %922, label %903

903:                                              ; preds = %900, %912
  %904 = phi i64 [ %918, %912 ], [ 1, %900 ]
  %905 = sub nsw i64 %22, %904
  %906 = icmp sgt i64 %904, %22
  br i1 %906, label %1669, label %907

907:                                              ; preds = %903
  %908 = add nuw i64 %905, 1
  %909 = icmp ugt i64 %905, 9223372036854775806
  %910 = icmp sgt i64 %908, %897
  %911 = select i1 %909, i1 true, i1 %910
  br i1 %911, label %1669, label %912

912:                                              ; preds = %907
  %913 = getelementptr double, ptr %902, i64 %904
  %914 = load double, ptr %913, align 8, !tbaa !12
  %915 = getelementptr double, ptr %896, i64 %905
  store double %914, ptr %915, align 8, !tbaa !12
  %916 = icmp ne i64 %904, %22
  %917 = zext i1 %916 to i64
  %918 = add nuw nsw i64 %904, %917
  br i1 %916, label %903, label %919, !llvm.loop !46

919:                                              ; preds = %912
  %920 = load i32, ptr %45, align 8, !tbaa !5
  %921 = icmp eq i32 %920, 0
  br i1 %921, label %922, label %1671

922:                                              ; preds = %900, %919
  %923 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %8, double noundef 0.000000e+00) #15
  %924 = extractvalue { ptr, i64 } %923, 1
  %925 = load i32, ptr %45, align 8, !tbaa !5
  %926 = icmp eq i32 %925, 0
  br i1 %926, label %927, label %1671

927:                                              ; preds = %922
  %928 = extractvalue { ptr, i64 } %923, 0
  %929 = getelementptr i8, ptr %928, i64 -8
  %930 = icmp eq i64 %897, 0
  %931 = add i64 %897, -1
  %932 = getelementptr i8, ptr %896, i64 -8
  br i1 %561, label %933, label %983

933:                                              ; preds = %927, %977
  %934 = phi i64 [ %982, %977 ], [ 1, %927 ]
  %935 = add i64 %934, %9
  br i1 %930, label %936, label %944

936:                                              ; preds = %933
  %937 = icmp slt i64 %935, 1
  %938 = icmp sgt i64 %935, %792
  %939 = select i1 %937, i1 true, i1 %938
  br i1 %939, label %1669, label %940

940:                                              ; preds = %936
  %941 = getelementptr double, ptr %798, i64 %935
  %942 = load double, ptr %941, align 8, !tbaa !12
  %943 = icmp sgt i64 %934, %924
  br i1 %943, label %1669, label %977

944:                                              ; preds = %933
  %945 = add i64 %935, -1
  %946 = call i64 @llvm.smin.i64(i64 %945, i64 %931)
  %947 = icmp sgt i64 %946, -1
  br i1 %947, label %948, label %974

948:                                              ; preds = %944
  %949 = load i32, ptr %45, align 8
  %950 = icmp eq i32 %949, 0
  br label %951

951:                                              ; preds = %948, %966
  %952 = phi double [ %970, %966 ], [ 0.000000e+00, %948 ]
  %953 = phi i64 [ %973, %966 ], [ 0, %948 ]
  %954 = sub i64 %935, %953
  %955 = icmp slt i64 %954, 1
  %956 = icmp sgt i64 %954, %792
  %957 = select i1 %955, i1 true, i1 %956
  br i1 %957, label %1669, label %958

958:                                              ; preds = %951
  %959 = getelementptr double, ptr %798, i64 %954
  %960 = load double, ptr %959, align 8, !tbaa !12
  br i1 %950, label %961, label %1675

961:                                              ; preds = %958
  %962 = sub i64 %897, %953
  %963 = icmp slt i64 %962, 1
  %964 = icmp sgt i64 %962, %897
  %965 = or i1 %963, %964
  br i1 %965, label %1669, label %966

966:                                              ; preds = %961
  %967 = getelementptr double, ptr %932, i64 %962
  %968 = load double, ptr %967, align 8, !tbaa !12
  %969 = fmul double %960, %968
  %970 = fadd double %952, %969
  %971 = icmp ne i64 %953, %946
  %972 = zext i1 %971 to i64
  %973 = add nuw nsw i64 %953, %972
  br i1 %971, label %951, label %974, !llvm.loop !47

974:                                              ; preds = %966, %944
  %975 = phi double [ 0.000000e+00, %944 ], [ %970, %966 ]
  %976 = icmp sgt i64 %934, %924
  br i1 %976, label %1669, label %977

977:                                              ; preds = %974, %940
  %978 = phi double [ %942, %940 ], [ %975, %974 ]
  %979 = getelementptr double, ptr %929, i64 %934
  store double %978, ptr %979, align 8, !tbaa !12
  %980 = icmp ne i64 %934, %8
  %981 = zext i1 %980 to i64
  %982 = add nuw nsw i64 %934, %981
  br i1 %980, label %933, label %983, !llvm.loop !48

983:                                              ; preds = %977, %927
  %984 = load i32, ptr %45, align 8, !tbaa !5
  %985 = icmp eq i32 %984, 0
  br i1 %985, label %986, label %1671

986:                                              ; preds = %983
  %987 = icmp slt i64 %513, 1
  br i1 %987, label %1669, label %988

988:                                              ; preds = %986
  %989 = load double, ptr %512, align 8, !tbaa !12
  %990 = fcmp olt double %11, 0.000000e+00
  br i1 %990, label %1669, label %991

991:                                              ; preds = %988
  %992 = call double @log(double noundef %11) #14, !tbaa !14
  %993 = load i32, ptr %45, align 8, !tbaa !5
  %994 = icmp eq i32 %993, 0
  br i1 %994, label %995, label %1671

995:                                              ; preds = %991
  %996 = fsub double %989, %10
  %997 = fcmp oeq double %11, 0.000000e+00
  %998 = fcmp oeq double %989, %10
  %999 = select i1 %997, i1 %998, i1 false
  %1000 = select i1 %999, double 1.000000e+00, double %11
  %1001 = fdiv double %996, %1000
  %1002 = fmul double %1001, %1001
  %1003 = fmul double %1002, 5.000000e-01
  %1004 = fsub double 0xBFED67F1C864BEB4, %1003
  %1005 = fcmp une double %989, %10
  %1006 = select i1 %997, i1 %1005, i1 false
  %1007 = select i1 %1006, double 0.000000e+00, double %992
  %1008 = fsub double %1004, %1007
  %1009 = fsub double %1008, %989
  %1010 = load double, ptr %0, align 8, !tbaa !12
  %1011 = fsub double %989, %1010
  br i1 %90, label %1012, label %1014

1012:                                             ; preds = %995
  %1013 = icmp eq i64 %1, 2
  br i1 %1013, label %1669, label %1016

1014:                                             ; preds = %995
  %1015 = fadd double %1010, 0.000000e+00
  br label %1076

1016:                                             ; preds = %1012
  %1017 = getelementptr i8, ptr %0, i64 16
  %1018 = load double, ptr %1017, align 8, !tbaa !12
  %1019 = fadd double %1010, %1018
  %1020 = call double @exp(double noundef %1018) #14, !tbaa !14
  %1021 = load i32, ptr %45, align 8, !tbaa !5
  %1022 = icmp eq i32 %1021, 0
  br i1 %1022, label %1023, label %1674

1023:                                             ; preds = %1016
  %1024 = fcmp olt double %23, 0.000000e+00
  br i1 %1024, label %1672, label %1025

1025:                                             ; preds = %1023
  %1026 = call double @log(double noundef %23) #14, !tbaa !14
  %1027 = load i32, ptr %45, align 8, !tbaa !5
  %1028 = icmp eq i32 %1027, 0
  br i1 %1028, label %1029, label %1674

1029:                                             ; preds = %1025
  %1030 = fcmp oeq double %23, 0.000000e+00
  %1031 = fcmp oeq double %1020, 0.000000e+00
  %1032 = select i1 %1030, i1 %1031, i1 false
  %1033 = select i1 %1032, double 1.000000e+00, double %23
  %1034 = fdiv double %1020, %1033
  %1035 = fmul double %1034, %1034
  %1036 = fmul double %1035, 5.000000e-01
  %1037 = fsub double 0xBFED67F1C864BEB4, %1036
  %1038 = fcmp une double %1020, 0.000000e+00
  %1039 = select i1 %1030, i1 %1038, i1 false
  %1040 = select i1 %1039, double 0.000000e+00, double %1026
  %1041 = fsub double %1037, %1040
  %1042 = fcmp olt double %1020, 0.000000e+00
  %1043 = fcmp oeq double %1020, 0.000000e+00
  br label %1044

1044:                                             ; preds = %1062, %1029
  %1045 = phi double [ %1041, %1029 ], [ %1072, %1062 ]
  %1046 = phi i64 [ 1, %1029 ], [ %1075, %1062 ]
  %1047 = add nuw i64 %1046, 3
  %1048 = icmp slt i64 %1047, 1
  %1049 = icmp sgt i64 %1047, %1
  %1050 = or i1 %1048, %1049
  br i1 %1050, label %1672, label %1051

1051:                                             ; preds = %1044
  %1052 = getelementptr double, ptr %437, i64 %1047
  %1053 = load double, ptr %1052, align 8, !tbaa !12
  br i1 %1042, label %1672, label %1054

1054:                                             ; preds = %1051
  %1055 = call double @log(double noundef %1020) #14, !tbaa !14
  %1056 = load i32, ptr %45, align 8, !tbaa !5
  %1057 = icmp eq i32 %1056, 0
  br i1 %1057, label %1058, label %1674

1058:                                             ; preds = %1054
  br i1 %1043, label %1059, label %1062

1059:                                             ; preds = %1058
  %1060 = fcmp oeq double %1053, 0.000000e+00
  br i1 %1060, label %1062, label %1061

1061:                                             ; preds = %1059
  br label %1062

1062:                                             ; preds = %1058, %1059, %1061
  %1063 = phi double [ 1.000000e+00, %1059 ], [ %1020, %1058 ], [ %1020, %1061 ]
  %1064 = fdiv double %1053, %1063
  %1065 = fmul double %1064, %1064
  %1066 = fmul double %1065, 5.000000e-01
  %1067 = fsub double 0xBFED67F1C864BEB4, %1066
  %1068 = fcmp une double %1053, 0.000000e+00
  %1069 = select i1 %1043, i1 %1068, i1 false
  %1070 = select i1 %1069, double 0.000000e+00, double %1055
  %1071 = fsub double %1067, %1070
  %1072 = fadd double %1045, %1071
  %1073 = icmp ne i64 %1046, %17
  %1074 = zext i1 %1073 to i64
  %1075 = add nuw nsw i64 %1046, %1074
  br i1 %1073, label %1044, label %1076, !llvm.loop !49

1076:                                             ; preds = %1062, %1014
  %1077 = phi double [ %1015, %1014 ], [ %1019, %1062 ]
  %1078 = phi double [ 0.000000e+00, %1014 ], [ %1072, %1062 ]
  br i1 %24, label %1079, label %1166

1079:                                             ; preds = %1076
  %1080 = add i64 %92, 1
  %1081 = icmp ugt i64 %92, 9223372036854775806
  %1082 = icmp sgt i64 %1080, %1
  %1083 = or i1 %1081, %1082
  br i1 %1083, label %1669, label %1084

1084:                                             ; preds = %1079
  %1085 = getelementptr double, ptr %0, i64 %1080
  %1086 = getelementptr i8, ptr %1085, i64 -8
  %1087 = load double, ptr %1086, align 8, !tbaa !12
  %1088 = fadd double %423, %1087
  %1089 = fcmp olt double %30, 0.000000e+00
  br i1 %1089, label %1669, label %1090

1090:                                             ; preds = %1084
  %1091 = call double @log(double noundef %30) #14, !tbaa !14
  %1092 = load i32, ptr %45, align 8, !tbaa !5
  %1093 = icmp eq i32 %1092, 0
  br i1 %1093, label %1094, label %1671

1094:                                             ; preds = %1090
  %1095 = fsub double %425, %29
  %1096 = fcmp oeq double %30, 0.000000e+00
  br i1 %1096, label %1097, label %1100

1097:                                             ; preds = %1094
  %1098 = fcmp oeq double %425, %29
  br i1 %1098, label %1100, label %1099

1099:                                             ; preds = %1097
  br label %1100

1100:                                             ; preds = %1094, %1097, %1099
  %1101 = phi double [ 1.000000e+00, %1097 ], [ %30, %1094 ], [ %30, %1099 ]
  %1102 = fdiv double %1095, %1101
  %1103 = fmul double %1102, %1102
  %1104 = fmul double %1103, 5.000000e-01
  %1105 = fsub double 0xBFED67F1C864BEB4, %1104
  %1106 = fcmp une double %425, %29
  %1107 = select i1 %1096, i1 %1106, i1 false
  %1108 = select i1 %1107, double 0.000000e+00, double %1091
  %1109 = fsub double %1105, %1108
  %1110 = fcmp olt double %424, 0.000000e+00
  br i1 %1110, label %1669, label %1111

1111:                                             ; preds = %1100
  %1112 = call double @log(double noundef %424) #14, !tbaa !14
  %1113 = load i32, ptr %45, align 8, !tbaa !5
  %1114 = icmp eq i32 %1113, 0
  br i1 %1114, label %1115, label %1671

1115:                                             ; preds = %1111
  %1116 = fcmp olt double %32, 0.000000e+00
  br i1 %1116, label %1669, label %1117

1117:                                             ; preds = %1115
  %1118 = call double @log(double noundef %32) #14, !tbaa !14
  %1119 = load i32, ptr %45, align 8, !tbaa !5
  %1120 = icmp eq i32 %1119, 0
  br i1 %1120, label %1121, label %1671

1121:                                             ; preds = %1117
  %1122 = fsub double %1112, %31
  %1123 = fcmp oeq double %32, 0.000000e+00
  br i1 %1123, label %1124, label %1127

1124:                                             ; preds = %1121
  %1125 = fcmp oeq double %1112, %31
  br i1 %1125, label %1127, label %1126

1126:                                             ; preds = %1124
  br label %1127

1127:                                             ; preds = %1121, %1124, %1126
  %1128 = phi double [ 1.000000e+00, %1124 ], [ %32, %1121 ], [ %32, %1126 ]
  %1129 = call double @log(double noundef %424) #14, !tbaa !14
  %1130 = load i32, ptr %45, align 8, !tbaa !5
  %1131 = icmp eq i32 %1130, 0
  br i1 %1131, label %1132, label %1671

1132:                                             ; preds = %1127
  %1133 = fdiv double %1122, %1128
  %1134 = fmul double %1133, %1133
  %1135 = fmul double %1134, 5.000000e-01
  %1136 = fsub double 0xBFED67F1C864BEB4, %1135
  %1137 = fcmp une double %1112, %31
  %1138 = select i1 %1123, i1 %1137, i1 false
  %1139 = select i1 %1138, double 0.000000e+00, double %1118
  %1140 = fsub double %1136, %1139
  %1141 = fsub double %1140, %1129
  %1142 = fadd double %1109, %1141
  %1143 = icmp slt i64 %25, 1
  br i1 %1143, label %1163, label %1144

1144:                                             ; preds = %1132
  %1145 = add nuw i64 %92, 2
  br label %1146

1146:                                             ; preds = %1144, %1153
  %1147 = phi double [ %1159, %1153 ], [ %1142, %1144 ]
  %1148 = phi i64 [ %1162, %1153 ], [ 1, %1144 ]
  %1149 = add i64 %1145, %1148
  %1150 = icmp slt i64 %1149, 1
  %1151 = icmp sgt i64 %1149, %1
  %1152 = or i1 %1150, %1151
  br i1 %1152, label %1669, label %1153

1153:                                             ; preds = %1146
  %1154 = getelementptr double, ptr %437, i64 %1149
  %1155 = load double, ptr %1154, align 8, !tbaa !12
  %1156 = fmul double %1155, %1155
  %1157 = fmul double %1156, 5.000000e-01
  %1158 = fsub double 0xBFED67F1C864BEB4, %1157
  %1159 = fadd double %1147, %1158
  %1160 = icmp ne i64 %1148, %25
  %1161 = zext i1 %1160 to i64
  %1162 = add nuw nsw i64 %1148, %1161
  br i1 %1160, label %1146, label %1163, !llvm.loop !50

1163:                                             ; preds = %1153, %1132
  %1164 = phi double [ %1142, %1132 ], [ %1159, %1153 ]
  %1165 = fadd double %1164, %1088
  br label %1166

1166:                                             ; preds = %1163, %1076
  %1167 = phi double [ 0.000000e+00, %1076 ], [ %1165, %1163 ]
  %1168 = load double, ptr %756, align 8, !tbaa !12
  %1169 = fcmp olt double %12, 0.000000e+00
  br i1 %1169, label %1669, label %1170

1170:                                             ; preds = %1166
  %1171 = call double @log(double noundef %12) #14, !tbaa !14
  %1172 = load i32, ptr %45, align 8, !tbaa !5
  %1173 = icmp eq i32 %1172, 0
  br i1 %1173, label %1174, label %1671

1174:                                             ; preds = %1170
  %1175 = fsub double %1168, %751
  %1176 = fcmp oeq double %12, 0.000000e+00
  %1177 = fcmp oeq double %1168, %751
  %1178 = select i1 %1176, i1 %1177, i1 false
  %1179 = select i1 %1178, double 1.000000e+00, double %12
  %1180 = fdiv double %1175, %1179
  %1181 = fmul double %1180, %1180
  %1182 = fmul double %1181, 5.000000e-01
  %1183 = fsub double 0xBFED67F1C864BEB4, %1182
  %1184 = fcmp une double %1168, %751
  %1185 = select i1 %1176, i1 %1184, i1 false
  %1186 = select i1 %1185, double 0.000000e+00, double %1171
  %1187 = fsub double %1183, %1186
  %1188 = fadd double %1009, %1167
  %1189 = fadd double %1011, %1188
  %1190 = fadd double %1077, %1189
  %1191 = fadd double %1078, %1190
  %1192 = fadd double %1191, %1187
  %1193 = call { ptr, i64 } @_ZN6rk_cpp6filledIdEENS_5arrayIT_EERNS_7contextElS2_(ptr noundef nonnull align 8 dereferenceable(16) %45, i64 noundef %3, double noundef 0.000000e+00) #15
  %1194 = extractvalue { ptr, i64 } %1193, 0
  %1195 = extractvalue { ptr, i64 } %1193, 1
  %1196 = load i32, ptr %45, align 8, !tbaa !5
  %1197 = icmp eq i32 %1196, 0
  br i1 %1197, label %1198, label %1671

1198:                                             ; preds = %1174
  %1199 = icmp eq i64 %3, 0
  %1200 = getelementptr i8, ptr %4, i64 -8
  %1201 = getelementptr i8, ptr %1194, i64 -8
  br i1 %1199, label %1655, label %1202

1202:                                             ; preds = %1198
  %1203 = icmp eq i64 %36, 1
  %1204 = fmul double %37, %37
  %1205 = fdiv double 1.000000e+00, %1204
  %1206 = fcmp ogt double %1205, 0.000000e+00
  %1207 = fcmp ugt double %1205, 0x41D0000000000000
  %1208 = fadd double %1205, 3.000000e+00
  %1209 = fadd double %1205, 4.000000e+00
  %1210 = fadd double %1209, 3.000000e+00
  %1211 = fadd double %1205, 8.000000e+00
  %1212 = fadd double %1211, 3.000000e+00
  %1213 = fadd double %1205, 2.000000e+00
  %1214 = fadd double %1209, 2.000000e+00
  %1215 = fadd double %1211, 2.000000e+00
  %1216 = fadd double %1205, 1.000000e+00
  %1217 = fadd double %1209, 1.000000e+00
  %1218 = fadd double %1211, 1.000000e+00
  %1219 = fadd double %1205, 1.200000e+01
  %1220 = fadd double %1219, 1.000000e+00
  %1221 = fadd double %1219, 2.000000e+00
  %1222 = fadd double %1219, 3.000000e+00
  %1223 = fadd double %1205, 1.600000e+01
  %1224 = fadd double %1223, 3.000000e+00
  %1225 = fadd double %1205, 2.000000e+01
  %1226 = fadd double %1225, 3.000000e+00
  %1227 = fadd double %1205, 2.400000e+01
  %1228 = fadd double %1227, 3.000000e+00
  %1229 = fadd double %1223, 2.000000e+00
  %1230 = fadd double %1225, 2.000000e+00
  %1231 = fadd double %1227, 2.000000e+00
  %1232 = fadd double %1223, 1.000000e+00
  %1233 = fadd double %1225, 1.000000e+00
  %1234 = fadd double %1227, 1.000000e+00
  %1235 = fadd double %1205, 2.800000e+01
  %1236 = fadd double %1235, 1.000000e+00
  %1237 = fadd double %1235, 2.000000e+00
  %1238 = fadd double %1235, 3.000000e+00
  %1239 = fadd double %1205, 3.200000e+01
  %1240 = fadd double %1239, 3.000000e+00
  %1241 = fadd double %1205, 3.600000e+01
  %1242 = fadd double %1241, 3.000000e+00
  %1243 = fadd double %1205, 4.000000e+01
  %1244 = fadd double %1243, 3.000000e+00
  %1245 = fadd double %1239, 2.000000e+00
  %1246 = fadd double %1241, 2.000000e+00
  %1247 = fadd double %1243, 2.000000e+00
  %1248 = fadd double %1239, 1.000000e+00
  %1249 = fadd double %1241, 1.000000e+00
  %1250 = fadd double %1243, 1.000000e+00
  %1251 = fadd double %1205, 4.400000e+01
  %1252 = fadd double %1251, 1.000000e+00
  %1253 = fadd double %1251, 2.000000e+00
  %1254 = fadd double %1251, 3.000000e+00
  %1255 = fadd double %1205, 4.800000e+01
  %1256 = fadd double %1255, 3.000000e+00
  %1257 = fadd double %1205, 5.200000e+01
  %1258 = fadd double %1257, 3.000000e+00
  %1259 = fadd double %1205, 5.600000e+01
  %1260 = fadd double %1259, 3.000000e+00
  %1261 = fadd double %1255, 2.000000e+00
  %1262 = fadd double %1257, 2.000000e+00
  %1263 = fadd double %1259, 2.000000e+00
  %1264 = fadd double %1255, 1.000000e+00
  %1265 = fadd double %1257, 1.000000e+00
  %1266 = fadd double %1259, 1.000000e+00
  %1267 = fadd double %1205, 6.000000e+01
  %1268 = fadd double %1267, 1.000000e+00
  %1269 = fadd double %1267, 2.000000e+00
  %1270 = fadd double %1267, 3.000000e+00
  %1271 = fcmp oge double %1205, 2.560000e+02
  %1272 = fcmp one double %1205, 0x7FF0000000000000
  %1273 = and i1 %1271, %1272
  %1274 = call double @llvm.log.f64(double %1205)
  %1275 = fdiv double 1.000000e+00, %1205
  %1276 = fmul double %1275, %1275
  %1277 = fadd double %1274, -1.000000e+00
  %1278 = fadd double %1205, -5.000000e-01
  br label %1279

1279:                                             ; preds = %1647, %1202
  %1280 = phi i32 [ 0, %1202 ], [ %1645, %1647 ]
  %1281 = phi i64 [ 1, %1202 ], [ %1652, %1647 ]
  %1282 = icmp sgt i64 %1281, %5
  br i1 %1282, label %1669, label %1283

1283:                                             ; preds = %1279
  %1284 = getelementptr i64, ptr %1200, i64 %1281
  %1285 = load i64, ptr %1284, align 8, !tbaa !25
  %1286 = icmp slt i64 %1285, 1
  %1287 = icmp sgt i64 %1285, %924
  %1288 = select i1 %1286, i1 true, i1 %1287
  br i1 %1288, label %1669, label %1289

1289:                                             ; preds = %1283
  %1290 = getelementptr double, ptr %929, i64 %1285
  %1291 = load double, ptr %1290, align 8, !tbaa !12
  %1292 = icmp sgt i64 %1281, %3
  br i1 %1203, label %1293, label %1613

1293:                                             ; preds = %1289
  br i1 %1292, label %1672, label %1294

1294:                                             ; preds = %1293
  %1295 = getelementptr i64, ptr %719, i64 %1281
  %1296 = load i64, ptr %1295, align 8, !tbaa !25
  %1297 = icmp sgt i64 %1296, 0
  br i1 %1297, label %1298, label %1306

1298:                                             ; preds = %1294
  %1299 = uitofp nneg i64 %1296 to double
  %1300 = fadd double %1299, 1.000000e+00
  %1301 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1300) #15
  %1302 = load i32, ptr %45, align 8, !tbaa !5
  %1303 = icmp eq i32 %1302, 0
  br i1 %1303, label %1304, label %1674

1304:                                             ; preds = %1298
  %1305 = fneg double %1301
  br label %1310

1306:                                             ; preds = %1294
  %1307 = icmp sgt i64 %1296, -1
  br i1 %1307, label %1308, label %1604

1308:                                             ; preds = %1306
  %1309 = uitofp nneg i64 %1296 to double
  br label %1310

1310:                                             ; preds = %1308, %1304
  %1311 = phi double [ %1309, %1308 ], [ %1299, %1304 ]
  %1312 = phi i32 [ %1280, %1308 ], [ 0, %1304 ]
  %1313 = phi double [ 0.000000e+00, %1308 ], [ %1305, %1304 ]
  %1314 = fcmp oge double %1291, 0.000000e+00
  %1315 = and i1 %1206, %1314
  br i1 %1315, label %1316, label %1604

1316:                                             ; preds = %1310
  %1317 = icmp samesign ugt i64 %1296, 64
  %1318 = or i1 %1207, %1317
  %1319 = icmp eq i64 %1296, 0
  %1320 = or i1 %1318, %1319
  br i1 %1320, label %1546, label %1321

1321:                                             ; preds = %1316
  %1322 = icmp samesign ugt i64 %1296, 11
  %1323 = icmp samesign ugt i64 %1296, 3
  %1324 = select i1 %1323, double %1208, double 1.000000e+00
  %1325 = icmp samesign ugt i64 %1296, 7
  %1326 = select i1 %1325, double %1210, double 1.000000e+00
  %1327 = fmul double %1324, %1326
  %1328 = fmul double %1212, %1327
  %1329 = select i1 %1322, double %1328, double %1327
  %1330 = icmp samesign ugt i64 %1296, 10
  %1331 = icmp samesign ugt i64 %1296, 2
  %1332 = select i1 %1331, double %1213, double 1.000000e+00
  %1333 = icmp samesign ugt i64 %1296, 6
  %1334 = select i1 %1333, double %1214, double 1.000000e+00
  %1335 = fmul double %1332, %1334
  %1336 = fmul double %1215, %1335
  %1337 = select i1 %1330, double %1336, double %1335
  %1338 = icmp samesign ugt i64 %1296, 9
  %1339 = icmp eq i64 %1296, 1
  %1340 = select i1 %1339, double 1.000000e+00, double %1216
  %1341 = icmp samesign ugt i64 %1296, 5
  %1342 = select i1 %1341, double %1217, double 1.000000e+00
  %1343 = fmul double %1340, %1342
  %1344 = fmul double %1218, %1343
  %1345 = select i1 %1338, double %1344, double %1343
  %1346 = icmp samesign ugt i64 %1296, 8
  %1347 = icmp samesign ugt i64 %1296, 4
  %1348 = select i1 %1347, double %1209, double 1.000000e+00
  %1349 = fmul double %1205, %1348
  %1350 = select i1 %1346, double %1211, double 1.000000e+00
  %1351 = fmul double %1350, %1349
  %1352 = fmul double %1219, %1351
  %1353 = fmul double %1220, %1345
  %1354 = fmul double %1221, %1337
  %1355 = fmul double %1222, %1329
  %1356 = icmp samesign ult i64 %1296, 17
  br i1 %1356, label %1357, label %1376

1357:                                             ; preds = %1321
  %1358 = icmp eq i64 %1296, 16
  %1359 = select i1 %1358, double %1355, double %1329
  %1360 = icmp samesign ugt i64 %1296, 14
  %1361 = select i1 %1360, double %1354, double %1337
  %1362 = icmp samesign ugt i64 %1296, 13
  %1363 = select i1 %1362, double %1353, double %1345
  %1364 = icmp samesign ugt i64 %1296, 12
  %1365 = select i1 %1364, double %1352, double %1351
  %1366 = fmul double %1365, %1363
  %1367 = fmul double %1361, %1359
  %1368 = fmul double %1366, %1367
  %1369 = fcmp olt double %1368, 0.000000e+00
  br i1 %1369, label %1672, label %1370

1370:                                             ; preds = %1357
  %1371 = call double @log(double noundef %1368) #14, !tbaa !14, !noalias !51
  %1372 = load i32, ptr %45, align 8, !tbaa !5
  %1373 = icmp eq i32 %1372, 0
  br i1 %1373, label %1374, label %1674

1374:                                             ; preds = %1370
  %1375 = fadd double %1371, 0.000000e+00
  br label %1546

1376:                                             ; preds = %1321
  %1377 = icmp samesign ugt i64 %1296, 27
  %1378 = icmp samesign ugt i64 %1296, 23
  %1379 = icmp samesign ugt i64 %1296, 19
  %1380 = fmul double %1224, %1355
  %1381 = select i1 %1379, double %1380, double %1355
  %1382 = fmul double %1226, %1381
  %1383 = select i1 %1378, double %1382, double %1381
  %1384 = fmul double %1228, %1383
  %1385 = select i1 %1377, double %1384, double %1383
  %1386 = icmp samesign ugt i64 %1296, 26
  %1387 = icmp samesign ugt i64 %1296, 22
  %1388 = icmp samesign ugt i64 %1296, 18
  %1389 = fmul double %1229, %1354
  %1390 = select i1 %1388, double %1389, double %1354
  %1391 = fmul double %1230, %1390
  %1392 = select i1 %1387, double %1391, double %1390
  %1393 = fmul double %1231, %1392
  %1394 = select i1 %1386, double %1393, double %1392
  %1395 = icmp samesign ugt i64 %1296, 25
  %1396 = icmp samesign ugt i64 %1296, 21
  %1397 = icmp eq i64 %1296, 17
  %1398 = fmul double %1232, %1353
  %1399 = select i1 %1397, double %1353, double %1398
  %1400 = fmul double %1233, %1399
  %1401 = select i1 %1396, double %1400, double %1399
  %1402 = fmul double %1234, %1401
  %1403 = select i1 %1395, double %1402, double %1401
  %1404 = icmp samesign ugt i64 %1296, 24
  %1405 = icmp samesign ugt i64 %1296, 20
  %1406 = fmul double %1223, %1352
  %1407 = fmul double %1225, %1406
  %1408 = select i1 %1405, double %1407, double %1406
  %1409 = fmul double %1227, %1408
  %1410 = select i1 %1404, double %1409, double %1408
  %1411 = icmp samesign ugt i64 %1296, 28
  %1412 = icmp samesign ugt i64 %1296, 29
  %1413 = icmp samesign ugt i64 %1296, 30
  %1414 = icmp samesign ugt i64 %1296, 31
  %1415 = fmul double %1235, %1410
  %1416 = select i1 %1411, double %1415, double %1410
  %1417 = fmul double %1236, %1403
  %1418 = select i1 %1412, double %1417, double %1403
  %1419 = fmul double %1237, %1394
  %1420 = select i1 %1413, double %1419, double %1394
  %1421 = fmul double %1238, %1385
  %1422 = select i1 %1414, double %1421, double %1385
  %1423 = fmul double %1416, %1418
  %1424 = fmul double %1420, %1422
  %1425 = fmul double %1423, %1424
  %1426 = fcmp olt double %1425, 0.000000e+00
  br i1 %1426, label %1672, label %1427

1427:                                             ; preds = %1376
  %1428 = call double @log(double noundef %1425) #14, !tbaa !14, !noalias !54
  %1429 = load i32, ptr %45, align 8, !tbaa !5
  %1430 = icmp eq i32 %1429, 0
  br i1 %1430, label %1431, label %1674

1431:                                             ; preds = %1427
  %1432 = fadd double %1428, 0.000000e+00
  %1433 = icmp samesign ult i64 %1296, 33
  br i1 %1433, label %1546, label %1434

1434:                                             ; preds = %1431
  %1435 = icmp samesign ugt i64 %1296, 43
  %1436 = icmp samesign ugt i64 %1296, 35
  %1437 = select i1 %1436, double %1240, double 1.000000e+00
  %1438 = icmp samesign ugt i64 %1296, 39
  %1439 = select i1 %1438, double %1242, double 1.000000e+00
  %1440 = fmul double %1437, %1439
  %1441 = fmul double %1244, %1440
  %1442 = select i1 %1435, double %1441, double %1440
  %1443 = icmp samesign ugt i64 %1296, 42
  %1444 = icmp samesign ugt i64 %1296, 34
  %1445 = select i1 %1444, double %1245, double 1.000000e+00
  %1446 = icmp samesign ugt i64 %1296, 38
  %1447 = select i1 %1446, double %1246, double 1.000000e+00
  %1448 = fmul double %1445, %1447
  %1449 = fmul double %1247, %1448
  %1450 = select i1 %1443, double %1449, double %1448
  %1451 = icmp samesign ugt i64 %1296, 41
  %1452 = icmp eq i64 %1296, 33
  %1453 = select i1 %1452, double 1.000000e+00, double %1248
  %1454 = icmp samesign ugt i64 %1296, 37
  %1455 = select i1 %1454, double %1249, double 1.000000e+00
  %1456 = fmul double %1453, %1455
  %1457 = fmul double %1250, %1456
  %1458 = select i1 %1451, double %1457, double %1456
  %1459 = icmp samesign ugt i64 %1296, 40
  %1460 = icmp samesign ugt i64 %1296, 36
  %1461 = select i1 %1460, double %1241, double 1.000000e+00
  %1462 = fmul double %1239, %1461
  %1463 = fmul double %1243, %1462
  %1464 = select i1 %1459, double %1463, double %1462
  %1465 = fmul double %1251, %1464
  %1466 = fmul double %1252, %1458
  %1467 = fmul double %1253, %1450
  %1468 = fmul double %1254, %1442
  %1469 = icmp samesign ult i64 %1296, 49
  br i1 %1469, label %1470, label %1489

1470:                                             ; preds = %1434
  %1471 = icmp eq i64 %1296, 48
  %1472 = select i1 %1471, double %1468, double %1442
  %1473 = icmp samesign ugt i64 %1296, 46
  %1474 = select i1 %1473, double %1467, double %1450
  %1475 = icmp samesign ugt i64 %1296, 45
  %1476 = select i1 %1475, double %1466, double %1458
  %1477 = icmp samesign ugt i64 %1296, 44
  %1478 = select i1 %1477, double %1465, double %1464
  %1479 = fmul double %1478, %1476
  %1480 = fmul double %1474, %1472
  %1481 = fmul double %1479, %1480
  %1482 = fcmp olt double %1481, 0.000000e+00
  br i1 %1482, label %1672, label %1483

1483:                                             ; preds = %1470
  %1484 = call double @log(double noundef %1481) #14, !tbaa !14, !noalias !59
  %1485 = load i32, ptr %45, align 8, !tbaa !5
  %1486 = icmp eq i32 %1485, 0
  br i1 %1486, label %1487, label %1674

1487:                                             ; preds = %1483
  %1488 = fadd double %1432, %1484
  br label %1546

1489:                                             ; preds = %1434
  %1490 = icmp samesign ugt i64 %1296, 59
  %1491 = icmp samesign ugt i64 %1296, 55
  %1492 = icmp samesign ugt i64 %1296, 51
  %1493 = fmul double %1256, %1468
  %1494 = select i1 %1492, double %1493, double %1468
  %1495 = fmul double %1258, %1494
  %1496 = select i1 %1491, double %1495, double %1494
  %1497 = fmul double %1260, %1496
  %1498 = select i1 %1490, double %1497, double %1496
  %1499 = icmp samesign ugt i64 %1296, 58
  %1500 = icmp samesign ugt i64 %1296, 54
  %1501 = icmp samesign ugt i64 %1296, 50
  %1502 = fmul double %1261, %1467
  %1503 = select i1 %1501, double %1502, double %1467
  %1504 = fmul double %1262, %1503
  %1505 = select i1 %1500, double %1504, double %1503
  %1506 = fmul double %1263, %1505
  %1507 = select i1 %1499, double %1506, double %1505
  %1508 = icmp samesign ugt i64 %1296, 57
  %1509 = icmp samesign ugt i64 %1296, 53
  %1510 = icmp eq i64 %1296, 49
  %1511 = fmul double %1264, %1466
  %1512 = select i1 %1510, double %1466, double %1511
  %1513 = fmul double %1265, %1512
  %1514 = select i1 %1509, double %1513, double %1512
  %1515 = fmul double %1266, %1514
  %1516 = select i1 %1508, double %1515, double %1514
  %1517 = icmp samesign ugt i64 %1296, 56
  %1518 = icmp samesign ugt i64 %1296, 52
  %1519 = fmul double %1255, %1465
  %1520 = fmul double %1257, %1519
  %1521 = select i1 %1518, double %1520, double %1519
  %1522 = fmul double %1259, %1521
  %1523 = select i1 %1517, double %1522, double %1521
  %1524 = icmp samesign ugt i64 %1296, 60
  %1525 = icmp samesign ugt i64 %1296, 61
  %1526 = icmp samesign ugt i64 %1296, 62
  %1527 = icmp samesign ugt i64 %1296, 63
  %1528 = fmul double %1267, %1523
  %1529 = select i1 %1524, double %1528, double %1523
  %1530 = fmul double %1268, %1516
  %1531 = select i1 %1525, double %1530, double %1516
  %1532 = fmul double %1269, %1507
  %1533 = select i1 %1526, double %1532, double %1507
  %1534 = fmul double %1270, %1498
  %1535 = select i1 %1527, double %1534, double %1498
  %1536 = fmul double %1529, %1531
  %1537 = fmul double %1533, %1535
  %1538 = fmul double %1536, %1537
  %1539 = fcmp olt double %1538, 0.000000e+00
  br i1 %1539, label %1672, label %1540

1540:                                             ; preds = %1489
  %1541 = call double @log(double noundef %1538) #14, !tbaa !14, !noalias !62
  %1542 = load i32, ptr %45, align 8, !tbaa !5
  %1543 = icmp eq i32 %1542, 0
  br i1 %1543, label %1544, label %1674

1544:                                             ; preds = %1540
  %1545 = fadd double %1432, %1541
  br label %1546

1546:                                             ; preds = %1374, %1316, %1431, %1544, %1487
  %1547 = phi double [ %1375, %1374 ], [ 0.000000e+00, %1316 ], [ %1488, %1487 ], [ %1545, %1544 ], [ %1432, %1431 ]
  br i1 %1318, label %1548, label %1583

1548:                                             ; preds = %1546
  br i1 %1273, label %1549, label %1571

1549:                                             ; preds = %1548
  %1550 = fdiv double %1311, %1205
  %1551 = call double @log1p(double noundef %1550) #14, !tbaa !14, !noalias !65
  %1552 = load i32, ptr %45, align 8, !tbaa !5
  %1553 = icmp eq i32 %1552, 0
  br i1 %1553, label %1554, label %1674

1554:                                             ; preds = %1549
  %1555 = fadd double %1550, 1.000000e+00
  %1556 = fdiv double %1550, %1555
  %1557 = fmul double %1275, %1556
  %1558 = fdiv double %1275, %1555
  %1559 = fmul double %1558, %1558
  %1560 = fadd double %1276, %1559
  %1561 = fmul double %1275, %1558
  %1562 = fadd double %1561, %1560
  %1563 = fdiv double %1562, 3.600000e+02
  %1564 = fsub double 0x3FB5555555555555, %1563
  %1565 = fmul double %1557, %1564
  %1566 = fadd double %1277, %1551
  %1567 = fmul double %1566, %1311
  %1568 = fmul double %1278, %1551
  %1569 = fadd double %1568, %1567
  %1570 = fsub double %1569, %1565
  br label %1583

1571:                                             ; preds = %1548
  %1572 = fadd double %1205, %1311
  %1573 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1572) #15
  %1574 = load i32, ptr %45, align 8, !tbaa !5
  %1575 = icmp eq i32 %1574, 0
  br i1 %1575, label %1576, label %1674

1576:                                             ; preds = %1571
  %1577 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1205) #15
  %1578 = load i32, ptr %45, align 8, !tbaa !5
  %1579 = icmp eq i32 %1578, 0
  %1580 = fsub double %1573, %1577
  %1581 = select i1 %1579, double %1580, double 0.000000e+00
  %1582 = icmp eq i32 %1578, 0
  br i1 %1582, label %1583, label %1675

1583:                                             ; preds = %1554, %1546, %1576
  %1584 = phi double [ %1581, %1576 ], [ %1547, %1546 ], [ %1570, %1554 ]
  %1585 = fdiv double %1291, %1205
  %1586 = fcmp olt double %1585, -1.000000e+00
  br i1 %1586, label %1672, label %1587

1587:                                             ; preds = %1583
  %1588 = call double @log1p(double noundef %1585) #14, !tbaa !14
  %1589 = load i32, ptr %45, align 8, !tbaa !5
  %1590 = icmp eq i32 %1589, 0
  br i1 %1590, label %1591, label %1674

1591:                                             ; preds = %1587
  %1592 = fmul double %1205, %1588
  %1593 = fsub double %1584, %1592
  br i1 %1319, label %1594, label %1596

1594:                                             ; preds = %1591
  %1595 = fadd double %1593, 0.000000e+00
  br label %1604

1596:                                             ; preds = %1591
  %1597 = fdiv double %1205, %1291
  %1598 = fcmp olt double %1597, -1.000000e+00
  br i1 %1598, label %1672, label %1599

1599:                                             ; preds = %1596
  %1600 = call double @log1p(double noundef %1597) #14, !tbaa !14
  %1601 = load i32, ptr %45, align 8, !tbaa !5
  %1602 = freeze i32 %1601
  %1603 = icmp eq i32 %1602, 0
  br i1 %1603, label %1609, label %1639

1604:                                             ; preds = %1310, %1306, %1594
  %1605 = phi i32 [ 0, %1594 ], [ %1280, %1306 ], [ %1312, %1310 ]
  %1606 = phi double [ %1313, %1594 ], [ 0.000000e+00, %1306 ], [ %1313, %1310 ]
  %1607 = phi double [ %1595, %1594 ], [ 0xFFF0000000000000, %1306 ], [ 0xFFF0000000000000, %1310 ]
  %1608 = fadd double %1606, %1607
  br label %1643

1609:                                             ; preds = %1599
  %1610 = fmul double %1311, %1600
  %1611 = fsub double %1593, %1610
  %1612 = fadd double %1313, %1611
  br label %1639

1613:                                             ; preds = %1289
  br i1 %1292, label %1672, label %1614

1614:                                             ; preds = %1613
  %1615 = getelementptr i64, ptr %719, i64 %1281
  %1616 = load i64, ptr %1615, align 8, !tbaa !25
  %1617 = icmp sgt i64 %1616, -1
  br i1 %1617, label %1618, label %1643

1618:                                             ; preds = %1614
  %1619 = icmp eq i64 %1616, 0
  br i1 %1619, label %1620, label %1622

1620:                                             ; preds = %1618
  %1621 = fneg double %1291
  br label %1643

1622:                                             ; preds = %1618
  %1623 = fcmp olt double %1291, 0.000000e+00
  br i1 %1623, label %1672, label %1624

1624:                                             ; preds = %1622
  %1625 = call double @log(double noundef %1291) #14, !tbaa !14
  %1626 = load i32, ptr %45, align 8, !tbaa !5
  %1627 = icmp eq i32 %1626, 0
  br i1 %1627, label %1628, label %1674

1628:                                             ; preds = %1624
  %1629 = uitofp nneg i64 %1616 to double
  %1630 = fadd double %1629, 1.000000e+00
  %1631 = call noundef double @_ZN6rk_cpp8loggammaIdEEDaRNS_7contextET_(ptr noundef nonnull align 8 dereferenceable(16) %45, double noundef %1630) #15
  %1632 = load i32, ptr %45, align 8, !tbaa !5
  %1633 = freeze i32 %1632
  %1634 = icmp eq i32 %1633, 0
  br i1 %1634, label %1635, label %1639

1635:                                             ; preds = %1628
  %1636 = fmul double %1625, %1629
  %1637 = fsub double %1636, %1291
  %1638 = fsub double %1637, %1631
  br label %1639

1639:                                             ; preds = %1635, %1628, %1609, %1599
  %1640 = phi i32 [ %1602, %1599 ], [ %1602, %1609 ], [ %1633, %1628 ], [ %1633, %1635 ]
  %1641 = phi double [ 0.000000e+00, %1599 ], [ %1612, %1609 ], [ 0.000000e+00, %1628 ], [ %1638, %1635 ]
  %1642 = icmp eq i32 %1640, 0
  br i1 %1642, label %1643, label %1675

1643:                                             ; preds = %1614, %1620, %1604, %1639
  %1644 = phi double [ %1641, %1639 ], [ %1608, %1604 ], [ 0xFFF0000000000000, %1614 ], [ %1621, %1620 ]
  %1645 = phi i32 [ %1640, %1639 ], [ %1605, %1604 ], [ %1280, %1614 ], [ %1280, %1620 ]
  %1646 = icmp sgt i64 %1281, %1195
  br i1 %1646, label %1669, label %1647

1647:                                             ; preds = %1643
  %1648 = fmul double %16, %1644
  %1649 = getelementptr double, ptr %1201, i64 %1281
  store double %1648, ptr %1649, align 8, !tbaa !12
  %1650 = icmp ne i64 %1281, %3
  %1651 = zext i1 %1650 to i64
  %1652 = add nuw nsw i64 %1281, %1651
  br i1 %1650, label %1279, label %1653, !llvm.loop !68

1653:                                             ; preds = %1647
  %1654 = icmp eq i32 %1645, 0
  br i1 %1654, label %1655, label %1675

1655:                                             ; preds = %1198, %1653
  %1656 = shl nsw i64 %1195, 3
  %1657 = getelementptr inbounds i8, ptr %1194, i64 %1656
  %1658 = icmp eq i64 %1195, 0
  br i1 %1658, label %1666, label %1659

1659:                                             ; preds = %1655, %1659
  %1660 = phi double [ %1663, %1659 ], [ 0.000000e+00, %1655 ]
  %1661 = phi ptr [ %1664, %1659 ], [ %1194, %1655 ]
  %1662 = load double, ptr %1661, align 8, !tbaa !12
  %1663 = fadd double %1660, %1662
  %1664 = getelementptr inbounds nuw i8, ptr %1661, i64 8
  %1665 = icmp eq ptr %1664, %1657
  br i1 %1665, label %1666, label %1659, !llvm.loop !69

1666:                                             ; preds = %1659, %1655
  %1667 = phi double [ 0.000000e+00, %1655 ], [ %1663, %1659 ]
  %1668 = fadd double %1192, %1667
  br label %1675

1669:                                             ; preds = %809, %885, %839, %838, %832, %831, %907, %903, %974, %940, %936, %961, %951, %1146, %1643, %1283, %1279, %1166, %1115, %1100, %1084, %1079, %1012, %988, %986, %774, %750
  %1670 = phi i32 [ 3, %750 ], [ 8, %774 ], [ 3, %986 ], [ 4, %988 ], [ 3, %1012 ], [ 3, %1079 ], [ 4, %1084 ], [ 4, %1100 ], [ 4, %1115 ], [ 4, %1166 ], [ 3, %1279 ], [ 3, %1283 ], [ 3, %1643 ], [ 3, %1146 ], [ 3, %951 ], [ 3, %961 ], [ 3, %936 ], [ 3, %940 ], [ 3, %974 ], [ 3, %903 ], [ 3, %907 ], [ 3, %831 ], [ 3, %832 ], [ 3, %838 ], [ 3, %839 ], [ 3, %885 ], [ 3, %809 ]
  store i32 %1670, ptr %45, align 8, !tbaa !5
  br label %1671

1671:                                             ; preds = %830, %837, %820, %1669, %764, %1170, %991, %755, %891, %789, %894, %919, %922, %983, %1174, %1117, %1111, %1090, %1127
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %44) #13
  br label %1680

1672:                                             ; preds = %1051, %1044, %1622, %1613, %1596, %1583, %1489, %1470, %1376, %1357, %1293, %1023
  %1673 = phi i32 [ 4, %1023 ], [ 3, %1293 ], [ 4, %1357 ], [ 4, %1376 ], [ 4, %1470 ], [ 4, %1489 ], [ 4, %1583 ], [ 4, %1596 ], [ 3, %1613 ], [ 4, %1622 ], [ 3, %1044 ], [ 4, %1051 ]
  store i32 %1673, ptr %45, align 8, !tbaa !5
  br label %1674

1674:                                             ; preds = %1054, %1624, %1549, %1540, %1483, %1427, %1370, %1587, %1571, %1298, %1672, %1025, %1016
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %44) #13
  br label %1680

1675:                                             ; preds = %876, %958, %1576, %1639, %1666, %1653, %872
  %1676 = phi double [ %1668, %1666 ], [ 0.000000e+00, %1653 ], [ 0.000000e+00, %872 ], [ 0.000000e+00, %1639 ], [ 0.000000e+00, %1576 ], [ 0.000000e+00, %958 ], [ 0.000000e+00, %876 ]
  %1677 = load i32, ptr %45, align 8, !tbaa !5
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %44) #13
  %1678 = icmp eq i32 %1677, 0
  br i1 %1678, label %1679, label %1680

1679:                                             ; preds = %1675
  store double %1676, ptr %39, align 8, !tbaa !12
  br label %1680

1680:                                             ; preds = %236, %331, %325, %568, %699, %1674, %344, %359, %338, %330, %324, %315, %441, %449, %452, %567, %576, %156, %698, %645, %1671, %724, %593, %623, %616, %607, %468, %475, %496, %536, %529, %544, %541, %528, %389, %408, %416, %290, %246, %274, %166, %157, %177, %193, %102, %116, %114, %155, %128, %132, %256, %222, %209, %257, %223, %203, %285, %365, %371, %422, %509, %554, %601, %655, %741, %740, %53, %67, %81, %584, %745, %88, %74, %60, %1679, %1675
  %1681 = getelementptr inbounds nuw i8, ptr %45, i64 8
  %1682 = load ptr, ptr %1681, align 8, !tbaa !70
  %1683 = icmp eq ptr %1682, null
  br i1 %1683, label %1690, label %1684

1684:                                             ; preds = %1680, %1684
  %1685 = phi ptr [ %1687, %1684 ], [ %1682, %1680 ]
  %1686 = getelementptr inbounds nuw i8, ptr %1685, i64 8
  %1687 = load ptr, ptr %1686, align 8, !tbaa !71
  %1688 = load ptr, ptr %1685, align 8, !tbaa !73
  call void @free(ptr noundef %1688) #14
  call void @free(ptr noundef nonnull %1685) #14
  %1689 = icmp eq ptr %1687, null
  br i1 %1689, label %1690, label %1684, !llvm.loop !74

1690:                                             ; preds = %1684, %1680
  %1691 = load i32, ptr %45, align 8, !tbaa !5
  call void @llvm.lifetime.end.p0(i64 16, ptr nonnull %45) #13
  br label %1692

1692:                                             ; preds = %40, %1690
  %1693 = phi i32 [ %1691, %1690 ], [ 1, %40 ]
  ret i32 %1693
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
  store ptr %15, ptr %11, align 8, !tbaa !73
  %19 = getelementptr inbounds nuw i8, ptr %0, i64 8
  %20 = load ptr, ptr %19, align 8, !tbaa !70
  %21 = getelementptr inbounds nuw i8, ptr %11, i64 8
  store ptr %20, ptr %21, align 8, !tbaa !71
  store ptr %11, ptr %19, align 8, !tbaa !70
  br label %22

22:                                               ; preds = %18, %22
  %23 = phi i64 [ %25, %22 ], [ 0, %18 ]
  %24 = getelementptr inbounds nuw double, ptr %15, i64 %23
  store double %2, ptr %24, align 8, !tbaa !12
  %25 = add nuw nsw i64 %23, 1
  %26 = icmp eq i64 %25, %1
  br i1 %26, label %29, label %22, !llvm.loop !75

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
  br i1 %29, label %30, label %11, !llvm.loop !76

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
  store ptr %17, ptr %13, align 8, !tbaa !73
  %23 = getelementptr inbounds nuw i8, ptr %0, i64 8
  %24 = load ptr, ptr %23, align 8, !tbaa !70
  %25 = getelementptr inbounds nuw i8, ptr %13, i64 8
  store ptr %24, ptr %25, align 8, !tbaa !71
  store ptr %13, ptr %23, align 8, !tbaa !70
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
  %8 = load i64, ptr %7, align 8, !tbaa !36
  %9 = load i64, ptr %1, align 8, !tbaa !38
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
!25 = !{!26, !26, i64 0}
!26 = !{!"long", !8, i64 0}
!27 = distinct !{!27, !16}
!28 = distinct !{!28, !16}
!29 = distinct !{!29, !16}
!30 = distinct !{!30, !16}
!31 = distinct !{!31, !16}
!32 = distinct !{!32, !16}
!33 = distinct !{!33, !16}
!34 = distinct !{!34, !16}
!35 = distinct !{!35, !16}
!36 = !{!37, !26, i64 8}
!37 = !{!"_ZTSN6rk_cpp5rangeE", !26, i64 0, !26, i64 8}
!38 = !{!37, !26, i64 0}
!39 = distinct !{!39, !40, !16}
!40 = !{!"llvm.loop.mustprogress"}
!41 = distinct !{!41, !40, !16}
!42 = !{!43}
!43 = distinct !{!43, !44, !"_ZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE37_clEvENKUlvE_clEv: argument 0"}
!44 = distinct !{!44, !"_ZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE37_clEvENKUlvE_clEv"}
!45 = distinct !{!45, !16}
!46 = distinct !{!46, !16}
!47 = distinct !{!47, !16}
!48 = distinct !{!48, !16}
!49 = distinct !{!49, !16}
!50 = distinct !{!50, !16}
!51 = !{!52}
!52 = distinct !{!52, !53, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE1_clEvENKUlvE_clEv: argument 0"}
!53 = distinct !{!53, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE1_clEvENKUlvE_clEv"}
!54 = !{!55, !57}
!55 = distinct !{!55, !56, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE2_clEv: argument 0"}
!56 = distinct !{!56, !"_ZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE2_clEv"}
!57 = distinct !{!57, !58, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEv: argument 0"}
!58 = distinct !{!58, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEv"}
!59 = !{!60}
!60 = distinct !{!60, !61, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE1_clEvENKUlvE_clEv: argument 0"}
!61 = distinct !{!61, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE1_clEvENKUlvE_clEv"}
!62 = !{!63}
!63 = distinct !{!63, !64, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE2_clEvENKUlvE2_clEv: argument 0"}
!64 = distinct !{!64, !"_ZZZZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE2_clEvENKUlvE3_clEvENKUlvE2_clEvENKUlvE4_clEvENKUlvE2_clEvENKUlvE2_clEv"}
!65 = !{!66}
!66 = distinct !{!66, !67, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE4_clEvENKUlvE0_clEvENKUlvE_clEv: argument 0"}
!67 = distinct !{!67, !"_ZZZZZZZZZZZ25rk_epinow2_nb2_status_rawENK3$_0clEvENKUlvE56_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE3_clEvENKUlvE_clEvENKUlvE_clEvENKUlvE4_clEvENKUlvE0_clEvENKUlvE_clEv"}
!68 = distinct !{!68, !16}
!69 = distinct !{!69, !16}
!70 = !{!6, !10, i64 8}
!71 = !{!72, !10, i64 8}
!72 = !{!"_ZTSN6rk_cpp5ownerE", !11, i64 0, !10, i64 8}
!73 = !{!72, !11, i64 0}
!74 = distinct !{!74, !40, !16}
!75 = distinct !{!75, !40, !16}
!76 = distinct !{!76, !40, !16}
