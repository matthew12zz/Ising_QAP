; ModuleID = 'C:/Users/matth/Documents/GitHub/Ising_QAP/sol_annealing/.autopilot/db/a.g.ld.5.gdce.bc'
source_filename = "llvm-link"
target datalayout = "e-m:e-i64:64-i128:128-i256:256-i512:512-i1024:1024-i2048:2048-i4096:4096-n8:16:32:64-S128-v16:16-v24:32-v32:32-v48:64-v96:128-v192:256-v256:256-v512:512-v1024:1024"
target triple = "fpga64-xilinx-none"

%"struct.ap_uint<16>" = type { %"struct.ap_int_base<16, false>" }
%"struct.ap_int_base<16, false>" = type { %"struct.ssdm_int<16, false>" }
%"struct.ssdm_int<16, false>" = type { i16 }
%"struct.ap_uint<8>" = type { %"struct.ap_int_base<8, false>" }
%"struct.ap_int_base<8, false>" = type { %"struct.ssdm_int<8, false>" }
%"struct.ssdm_int<8, false>" = type { i8 }
%"struct.ap_int<32>" = type { %"struct.ap_int_base<32, false>" }
%"struct.ap_int_base<32, false>" = type { %"struct.ssdm_int<32, false>" }
%"struct.ssdm_int<32, false>" = type { i32 }

; Function Attrs: inaccessiblemem_or_argmemonly noinline
define void @apatb_pdit_qap_sa_ir([12 x %"struct.ap_uint<16>"]* %F, [12 x %"struct.ap_uint<16>"]* %D_mat, %"struct.ap_uint<8>"* %perm, %"struct.ap_int<32>"* %best_energy, %"struct.ap_uint<16>"* nocapture readonly %beta_start, %"struct.ap_uint<16>"* nocapture readonly %beta_step, %"struct.ap_uint<16>"* nocapture readonly %seed, i32 %num_steps) local_unnamed_addr #0 {
entry:
  %F_copy = alloca [12 x [12 x i16]], align 512
  %D_mat_copy = alloca [12 x [12 x i16]], align 512
  %perm_copy = alloca [12 x i8], align 512
  %best_energy_copy = alloca %"struct.ap_int<32>", align 512
  %0 = bitcast [12 x %"struct.ap_uint<16>"]* %F to [12 x [12 x %"struct.ap_uint<16>"]]*
  %1 = bitcast [12 x %"struct.ap_uint<16>"]* %D_mat to [12 x [12 x %"struct.ap_uint<16>"]]*
  %2 = bitcast %"struct.ap_uint<8>"* %perm to [12 x %"struct.ap_uint<8>"]*
  call fastcc void @copy_in([12 x [12 x %"struct.ap_uint<16>"]]* %0, [12 x [12 x i16]]* nonnull align 512 %F_copy, [12 x [12 x %"struct.ap_uint<16>"]]* %1, [12 x [12 x i16]]* nonnull align 512 %D_mat_copy, [12 x %"struct.ap_uint<8>"]* %2, [12 x i8]* nonnull align 512 %perm_copy, %"struct.ap_int<32>"* %best_energy, %"struct.ap_int<32>"* nonnull align 512 %best_energy_copy)
  %3 = getelementptr [12 x [12 x i16]], [12 x [12 x i16]]* %F_copy, i32 0, i32 0
  %4 = getelementptr [12 x [12 x i16]], [12 x [12 x i16]]* %D_mat_copy, i32 0, i32 0
  %5 = getelementptr [12 x i8], [12 x i8]* %perm_copy, i32 0, i32 0
  call void @apatb_pdit_qap_sa_hw([12 x i16]* %3, [12 x i16]* %4, i8* %5, %"struct.ap_int<32>"* %best_energy_copy, %"struct.ap_uint<16>"* %beta_start, %"struct.ap_uint<16>"* %beta_step, %"struct.ap_uint<16>"* %seed, i32 %num_steps)
  call fastcc void @copy_out([12 x [12 x %"struct.ap_uint<16>"]]* %0, [12 x [12 x i16]]* nonnull align 512 %F_copy, [12 x [12 x %"struct.ap_uint<16>"]]* %1, [12 x [12 x i16]]* nonnull align 512 %D_mat_copy, [12 x %"struct.ap_uint<8>"]* %2, [12 x i8]* nonnull align 512 %perm_copy, %"struct.ap_int<32>"* %best_energy, %"struct.ap_int<32>"* nonnull align 512 %best_energy_copy)
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @copy_in([12 x [12 x %"struct.ap_uint<16>"]]* readonly, [12 x [12 x i16]]* noalias align 512, [12 x [12 x %"struct.ap_uint<16>"]]* readonly, [12 x [12 x i16]]* noalias align 512, [12 x %"struct.ap_uint<8>"]* readonly, [12 x i8]* noalias align 512, %"struct.ap_int<32>"* readonly, %"struct.ap_int<32>"* noalias align 512) unnamed_addr #1 {
entry:
  call fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>"([12 x [12 x i16]]* align 512 %1, [12 x [12 x %"struct.ap_uint<16>"]]* %0)
  call fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>"([12 x [12 x i16]]* align 512 %3, [12 x [12 x %"struct.ap_uint<16>"]]* %2)
  call fastcc void @"onebyonecpy_hls.p0a12struct.ap_uint<8>"([12 x i8]* align 512 %5, [12 x %"struct.ap_uint<8>"]* %4)
  call fastcc void @"onebyonecpy_hls.p0struct.ap_int<32>"(%"struct.ap_int<32>"* align 512 %7, %"struct.ap_int<32>"* %6)
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @"onebyonecpy_hls.p0a12struct.ap_uint<8>"([12 x i8]* noalias align 512, [12 x %"struct.ap_uint<8>"]* noalias readonly) unnamed_addr #2 {
entry:
  %2 = icmp eq [12 x i8]* %0, null
  %3 = icmp eq [12 x %"struct.ap_uint<8>"]* %1, null
  %4 = or i1 %2, %3
  br i1 %4, label %ret, label %copy

copy:                                             ; preds = %entry
  br label %for.loop

for.loop:                                         ; preds = %for.loop, %copy
  %for.loop.idx7 = phi i64 [ 0, %copy ], [ %for.loop.idx.next, %for.loop ]
  %src.addr.0.0.05 = getelementptr [12 x %"struct.ap_uint<8>"], [12 x %"struct.ap_uint<8>"]* %1, i64 0, i64 %for.loop.idx7, i32 0, i32 0, i32 0
  %5 = getelementptr [12 x i8], [12 x i8]* %0, i64 0, i64 %for.loop.idx7
  %6 = load i8, i8* %src.addr.0.0.05, align 1
  store i8 %6, i8* %5, align 1
  %for.loop.idx.next = add nuw nsw i64 %for.loop.idx7, 1
  %exitcond = icmp ne i64 %for.loop.idx.next, 12
  br i1 %exitcond, label %for.loop, label %ret

ret:                                              ; preds = %for.loop, %entry
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @"onebyonecpy_hls.p0struct.ap_int<32>"(%"struct.ap_int<32>"* noalias align 512, %"struct.ap_int<32>"* noalias readonly) unnamed_addr #2 {
entry:
  %2 = icmp eq %"struct.ap_int<32>"* %0, null
  %3 = icmp eq %"struct.ap_int<32>"* %1, null
  %4 = or i1 %2, %3
  br i1 %4, label %ret, label %copy

copy:                                             ; preds = %entry
  %.0.0.04 = getelementptr %"struct.ap_int<32>", %"struct.ap_int<32>"* %1, i32 0, i32 0, i32 0, i32 0
  %.01.0.05 = getelementptr %"struct.ap_int<32>", %"struct.ap_int<32>"* %0, i32 0, i32 0, i32 0, i32 0
  %5 = load i32, i32* %.0.0.04, align 4
  store i32 %5, i32* %.01.0.05, align 512
  br label %ret

ret:                                              ; preds = %copy, %entry
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @copy_out([12 x [12 x %"struct.ap_uint<16>"]]*, [12 x [12 x i16]]* noalias readonly align 512, [12 x [12 x %"struct.ap_uint<16>"]]*, [12 x [12 x i16]]* noalias readonly align 512, [12 x %"struct.ap_uint<8>"]*, [12 x i8]* noalias readonly align 512, %"struct.ap_int<32>"*, %"struct.ap_int<32>"* noalias readonly align 512) unnamed_addr #3 {
entry:
  call fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>.99"([12 x [12 x %"struct.ap_uint<16>"]]* %0, [12 x [12 x i16]]* align 512 %1)
  call fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>.99"([12 x [12 x %"struct.ap_uint<16>"]]* %2, [12 x [12 x i16]]* align 512 %3)
  call fastcc void @"onebyonecpy_hls.p0a12struct.ap_uint<8>.89"([12 x %"struct.ap_uint<8>"]* %4, [12 x i8]* align 512 %5)
  call fastcc void @"onebyonecpy_hls.p0struct.ap_int<32>"(%"struct.ap_int<32>"* %6, %"struct.ap_int<32>"* align 512 %7)
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @"onebyonecpy_hls.p0a12struct.ap_uint<8>.89"([12 x %"struct.ap_uint<8>"]* noalias, [12 x i8]* noalias readonly align 512) unnamed_addr #2 {
entry:
  %2 = icmp eq [12 x %"struct.ap_uint<8>"]* %0, null
  %3 = icmp eq [12 x i8]* %1, null
  %4 = or i1 %2, %3
  br i1 %4, label %ret, label %copy

copy:                                             ; preds = %entry
  br label %for.loop

for.loop:                                         ; preds = %for.loop, %copy
  %for.loop.idx7 = phi i64 [ 0, %copy ], [ %for.loop.idx.next, %for.loop ]
  %5 = getelementptr [12 x i8], [12 x i8]* %1, i64 0, i64 %for.loop.idx7
  %dst.addr.0.0.06 = getelementptr [12 x %"struct.ap_uint<8>"], [12 x %"struct.ap_uint<8>"]* %0, i64 0, i64 %for.loop.idx7, i32 0, i32 0, i32 0
  %6 = load i8, i8* %5, align 1
  store i8 %6, i8* %dst.addr.0.0.06, align 1
  %for.loop.idx.next = add nuw nsw i64 %for.loop.idx7, 1
  %exitcond = icmp ne i64 %for.loop.idx.next, 12
  br i1 %exitcond, label %for.loop, label %ret

ret:                                              ; preds = %for.loop, %entry
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>"([12 x [12 x i16]]* noalias align 512, [12 x [12 x %"struct.ap_uint<16>"]]* noalias readonly) unnamed_addr #2 {
entry:
  %2 = icmp eq [12 x [12 x i16]]* %0, null
  %3 = icmp eq [12 x [12 x %"struct.ap_uint<16>"]]* %1, null
  %4 = or i1 %2, %3
  br i1 %4, label %ret, label %copy

copy:                                             ; preds = %entry
  br label %for.loop

for.loop:                                         ; preds = %for.loop.split, %copy
  %for.loop.idx16 = phi i64 [ 0, %copy ], [ %for.loop.idx.next, %for.loop.split ]
  br label %for.loop2

for.loop2:                                        ; preds = %for.loop2, %for.loop
  %for.loop.idx315 = phi i64 [ 0, %for.loop ], [ %for.loop.idx3.next, %for.loop2 ]
  %src.addr6.0.0.013 = getelementptr [12 x [12 x %"struct.ap_uint<16>"]], [12 x [12 x %"struct.ap_uint<16>"]]* %1, i64 0, i64 %for.loop.idx16, i64 %for.loop.idx315, i32 0, i32 0, i32 0
  %5 = getelementptr [12 x [12 x i16]], [12 x [12 x i16]]* %0, i64 0, i64 %for.loop.idx16, i64 %for.loop.idx315
  %6 = load i16, i16* %src.addr6.0.0.013, align 2
  store i16 %6, i16* %5, align 2
  %for.loop.idx3.next = add nuw nsw i64 %for.loop.idx315, 1
  %exitcond = icmp ne i64 %for.loop.idx3.next, 12
  br i1 %exitcond, label %for.loop2, label %for.loop.split

for.loop.split:                                   ; preds = %for.loop2
  %for.loop.idx.next = add nuw nsw i64 %for.loop.idx16, 1
  %exitcond17 = icmp ne i64 %for.loop.idx.next, 12
  br i1 %exitcond17, label %for.loop, label %ret

ret:                                              ; preds = %for.loop.split, %entry
  ret void
}

; Function Attrs: argmemonly noinline norecurse
define internal fastcc void @"onebyonecpy_hls.p0a12a12struct.ap_uint<16>.99"([12 x [12 x %"struct.ap_uint<16>"]]* noalias, [12 x [12 x i16]]* noalias readonly align 512) unnamed_addr #2 {
entry:
  %2 = icmp eq [12 x [12 x %"struct.ap_uint<16>"]]* %0, null
  %3 = icmp eq [12 x [12 x i16]]* %1, null
  %4 = or i1 %2, %3
  br i1 %4, label %ret, label %copy

copy:                                             ; preds = %entry
  br label %for.loop

for.loop:                                         ; preds = %for.loop.split, %copy
  %for.loop.idx16 = phi i64 [ 0, %copy ], [ %for.loop.idx.next, %for.loop.split ]
  br label %for.loop2

for.loop2:                                        ; preds = %for.loop2, %for.loop
  %for.loop.idx315 = phi i64 [ 0, %for.loop ], [ %for.loop.idx3.next, %for.loop2 ]
  %5 = getelementptr [12 x [12 x i16]], [12 x [12 x i16]]* %1, i64 0, i64 %for.loop.idx16, i64 %for.loop.idx315
  %dst.addr5.0.0.014 = getelementptr [12 x [12 x %"struct.ap_uint<16>"]], [12 x [12 x %"struct.ap_uint<16>"]]* %0, i64 0, i64 %for.loop.idx16, i64 %for.loop.idx315, i32 0, i32 0, i32 0
  %6 = load i16, i16* %5, align 2
  store i16 %6, i16* %dst.addr5.0.0.014, align 2
  %for.loop.idx3.next = add nuw nsw i64 %for.loop.idx315, 1
  %exitcond = icmp ne i64 %for.loop.idx3.next, 12
  br i1 %exitcond, label %for.loop2, label %for.loop.split

for.loop.split:                                   ; preds = %for.loop2
  %for.loop.idx.next = add nuw nsw i64 %for.loop.idx16, 1
  %exitcond17 = icmp ne i64 %for.loop.idx.next, 12
  br i1 %exitcond17, label %for.loop, label %ret

ret:                                              ; preds = %for.loop.split, %entry
  ret void
}

declare void @apatb_pdit_qap_sa_hw([12 x i16]*, [12 x i16]*, i8*, %"struct.ap_int<32>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, i32)

define void @pdit_qap_sa_hw_stub_wrapper([12 x i16]*, [12 x i16]*, i8*, %"struct.ap_int<32>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, i32) #4 {
entry:
  %8 = alloca [12 x [12 x %"struct.ap_uint<16>"]]
  %9 = alloca [12 x [12 x %"struct.ap_uint<16>"]]
  %10 = alloca [12 x %"struct.ap_uint<8>"]
  %11 = bitcast [12 x i16]* %0 to [12 x [12 x i16]]*
  %12 = bitcast [12 x i16]* %1 to [12 x [12 x i16]]*
  %13 = bitcast i8* %2 to [12 x i8]*
  call void @copy_out([12 x [12 x %"struct.ap_uint<16>"]]* %8, [12 x [12 x i16]]* %11, [12 x [12 x %"struct.ap_uint<16>"]]* %9, [12 x [12 x i16]]* %12, [12 x %"struct.ap_uint<8>"]* %10, [12 x i8]* %13, %"struct.ap_int<32>"* null, %"struct.ap_int<32>"* %3)
  %14 = bitcast [12 x [12 x %"struct.ap_uint<16>"]]* %8 to [12 x %"struct.ap_uint<16>"]*
  %15 = bitcast [12 x [12 x %"struct.ap_uint<16>"]]* %9 to [12 x %"struct.ap_uint<16>"]*
  %16 = bitcast [12 x %"struct.ap_uint<8>"]* %10 to %"struct.ap_uint<8>"*
  call void @pdit_qap_sa_hw_stub([12 x %"struct.ap_uint<16>"]* %14, [12 x %"struct.ap_uint<16>"]* %15, %"struct.ap_uint<8>"* %16, %"struct.ap_int<32>"* %3, %"struct.ap_uint<16>"* %4, %"struct.ap_uint<16>"* %5, %"struct.ap_uint<16>"* %6, i32 %7)
  call void @copy_in([12 x [12 x %"struct.ap_uint<16>"]]* %8, [12 x [12 x i16]]* %11, [12 x [12 x %"struct.ap_uint<16>"]]* %9, [12 x [12 x i16]]* %12, [12 x %"struct.ap_uint<8>"]* %10, [12 x i8]* %13, %"struct.ap_int<32>"* null, %"struct.ap_int<32>"* %3)
  ret void
}

declare void @pdit_qap_sa_hw_stub([12 x %"struct.ap_uint<16>"]*, [12 x %"struct.ap_uint<16>"]*, %"struct.ap_uint<8>"*, %"struct.ap_int<32>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, %"struct.ap_uint<16>"*, i32)

attributes #0 = { inaccessiblemem_or_argmemonly noinline "fpga.wrapper.func"="wrapper" }
attributes #1 = { argmemonly noinline norecurse "fpga.wrapper.func"="copyin" }
attributes #2 = { argmemonly noinline norecurse "fpga.wrapper.func"="onebyonecpy_hls" }
attributes #3 = { argmemonly noinline norecurse "fpga.wrapper.func"="copyout" }
attributes #4 = { "fpga.wrapper.func"="stub" }

!llvm.dbg.cu = !{}
!llvm.ident = !{!0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0, !0}
!llvm.module.flags = !{!1, !2, !3}
!blackbox_cfg = !{!4}

!0 = !{!"clang version 7.0.0 "}
!1 = !{i32 2, !"Dwarf Version", i32 4}
!2 = !{i32 2, !"Debug Info Version", i32 3}
!3 = !{i32 1, !"wchar_size", i32 4}
!4 = !{}
