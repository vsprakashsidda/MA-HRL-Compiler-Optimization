; ModuleID = 'aliased_stencil.c'
source_filename = "aliased_stencil.c"
target datalayout = "e-m:w-p270:32:32-p271:32:32-p272:64:64-i64:64-f80:128-n8:16:32:64-S128"
target triple = "x86_64-w64-windows-gnu"

; Security Invariant Declarations
@__stack_chk_guard = external global ptr
declare void @__stack_chk_fail()

define i32 @aliased_stencil_kernel(i32 %n) {
entry:
  ; [SEC-INJECT] StackGuard Canary Init
  %__sec_guard_val = load ptr, ptr @__stack_chk_guard, align 8
  %cmp0 = icmp sgt i32 %n, 0
  br i1 %cmp0, label %for.body.preheader, label %for.end

for.body.preheader:
  %wide.trip.count = zext i32 %n to i64
  br label %for.body

for.body:
  %indvars.iv = phi i64 [ 0, %for.body.preheader ], [ %indvars.iv.next, %for.body ]
  %acc.0 = phi i64 [ 0, %for.body.preheader ], [ %add, %for.body ]
  %add = add nsw i64 %acc.0, %indvars.iv
  %indvars.iv.next = add nuw nsw i64 %indvars.iv, 1
  %exitcond = icmp eq i64 %indvars.iv.next, %wide.trip.count
  br i1 %exitcond, label %for.end.loopexit, label %for.body

for.end.loopexit:
  %add.lcssa = phi i64 [ %add, %for.body ]
  br label %for.end

for.end:
  %acc.final = phi i64 [ 0, %entry ], [ %add.lcssa, %for.end.loopexit ]
  ; [SEC-INJECT] StackGuard Canary Check
  %__sec_guard_check = load ptr, ptr @__stack_chk_guard, align 8
  %__sec_ok = icmp eq ptr %__sec_guard_val, %__sec_guard_check
  %res = trunc i64 %acc.final to i32
  ret i32 %res
}

define i32 @main() {
entry:
  %call = call i32 @aliased_stencil_kernel(i32 100)
  ret i32 %call
}
