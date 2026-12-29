==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// LOADGLOBAL {Upval(_ENV), 'table' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'slice' Ks(1)} {T(0)}
{
 TValue *tab = R(1);
 TValue *key = K(1);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {T(0)} {local(slice, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CLOSURE {Proc%2} {T(0)}
raviV_op_closure(L, ci, cl, 1, 0);
base = ci->u.l.base;
// STOREGLOBAL {T(0)} {Upval(_ENV), 'buildtable' Ks(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(2);
 TValue *src = R(1);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CLOSE {local(slice, 0)}
{
 TValue *clsvar = R(0);
 luaF_close(L, clsvar, LUA_OK);
base = ci->u.l.base;
}
// RET {L1}
{
luaF_close(L, base, LUA_OK);
base = ci->u.l.base;
}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 0;
 if (wanted == -1) wanted = available;
 int j = 0;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
}
static int __ravifunc_2(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// TOFARRAY {local(A, 0)}
{
 TValue *ra = R(0);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// TOFARRAY {local(b, 1)}
{
 TValue *ra = R(1);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// TOINT {local(m, 2)}
{
 TValue *ra = R(2);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// TOINT {local(n, 3)}
{
 TValue *ra = R(3);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// NEWTABLE {T(0)}
{
 TValue *ra = R(5);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// MOV {T(0)} {local(columns, 4)}
{
 const TValue *src_reg = R(5);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {1 Kint(0)} {Tint(1)}
raviX__i_1 = 1LL;
// MOV {local(n, 3)} {Tint(2)}
{
TValue *reg = R(3);
raviX__i_2 = ivalue(reg);
}
// MOV {1 Kint(0)} {Tint(3)}
raviX__i_3 = 1LL;
// SUBii {Tint(1), Tint(3)} {Tint(1)}
{ raviX__i_1 = intop(-, raviX__i_1, raviX__i_3); }
// BR {L2}
goto L2;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
L2:
// ADDii {Tint(1), Tint(3)} {Tint(1)}
{ raviX__i_1 = intop(+, raviX__i_1, raviX__i_3); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(2), Tint(1)} {Tbool(4)}
{ raviX__i_4 = raviX__i_2 < raviX__i_1; }
// CBR {Tbool(4)} {L5, L4}
{ if (raviX__i_4 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(1)} {Tint(0)}
raviX__i_0 = raviX__i_1;
// MOV {Upval(0, Proc%1, slice)} {T(0)}
{
 const TValue *src_reg = cl->upvals[0]->v;
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(A, 0)} {T(1)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// SUBii {Tint(0), 1 Kint(0)} {Tint(7)}
{ raviX__i_7 = intop(-, raviX__i_0, 1LL); }
// MULii {Tint(7), local(m, 2)} {Tint(6)}
{ raviX__i_6 = intop(*, raviX__i_7, ivalue(R(2))); }
// ADDii {Tint(6), 1 Kint(0)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_6, 1LL); }
// MOV {local(m, 2)} {Tint(6)}
{
TValue *reg = R(2);
raviX__i_6 = ivalue(reg);
}
// CALL {T(0), T(1), Tint(5), Tint(6)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,5)) { luaD_growstack(L, 5); base = ci->u.l.base; }
{
 TValue *dst_reg = R(8);
 setivalue(dst_reg, raviX__i_6);
}
{
 TValue *dst_reg = R(7);
 setivalue(dst_reg, raviX__i_5);
}
 L->top = R(5) + 4;
{
 TValue *ra = R(5);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// TPUTik {T(0[0..])} {local(columns, 4), Tint(0)}
{
 TValue *tab = R(4);
 TValue *key = &ival0; ival0.value_.i = raviX__i_0;
 TValue *src = R(5);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// BR {L2}
goto L2;
L5:
// ADDii {local(n, 3), 1 Kint(0)} {Tint(0)}
{ raviX__i_0 = intop(+, ivalue(R(3)), 1LL); }
// MOV {local(b, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// TPUTik {T(0)} {local(columns, 4), Tint(0)}
{
 TValue *tab = R(4);
 TValue *key = &ival0; ival0.value_.i = raviX__i_0;
 TValue *src = R(5);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {local(columns, 4)} {T(0)}
{
 const TValue *src_reg = R(4);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(5);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
}
EXPORT LClosure *mymain(lua_State *L) {
 LClosure *cl = luaF_newLclosure(L, 1);
 setclLvalue(L, L->top, cl);
 luaD_inctop(L);
 cl->p = luaF_newproto(L);
 Proto *f = cl->p;
 f->ravi_jit.jit_function = __ravifunc_1;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 3, TValue);
 f->sizek = 3;
 for (int i = 0; i < 3; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "table", 5));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "slice", 5));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "buildtable", 10));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 1, Proto *);
 f->sizep = 1;
 for (int i = 0; i < 1; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 4;
 f->is_vararg = 0;
 f->maxstacksize = 7;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // slice
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = -1;
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
