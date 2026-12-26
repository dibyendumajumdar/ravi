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
// INIT {local(y, 0)}
{
 TValue *dst_reg = R(0);
 setnilvalue(dst_reg);
}
// CLOSURE {Proc%2} {T(0)}
raviV_op_closure(L, ci, cl, 2, 0);
base = ci->u.l.base;
// MOV {T(0)} {local(z, 1)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(z, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(2) + 1;
{
 TValue *ra = R(2);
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
// CLOSE {local(y, 0)}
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
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0;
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
// CLOSURE {Proc%3} {T(0)}
raviV_op_closure(L, ci, cl, 1, 0);
base = ci->u.l.base;
// MOV {T(0)} {local(x, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(x, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(1) + 1;
{
 TValue *ra = R(1);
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
// MOV {T(0[0..])} {Upval(0, Proc%1, y)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = cl->upvals[0]->v;
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// PUTik {9.967E1 Kflt(0)} {Upval(0, Proc%1, y), 1 Kint(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = &fval1; fval1.value_.n = 9.967E1;
 luaV_settable(L, tab, key, src);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[1]->v;
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETik {Upval(0, Proc%1, y), 1 Kint(0)} {T(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(2);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), T(1), 9.967E1 Kflt(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(3);
 setfltvalue(dst_reg, 9.967E1 );
}
 L->top = R(1) + 3;
{
 TValue *ra = R(1);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[1]->v;
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LEN {Upval(0, Proc%1, y)} {T(1)}
{
 TValue *len = R(2);
 TValue *obj = cl->upvals[0]->v;
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// TOINT {T(1)}
{
 TValue *ra = R(2);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOV {T(1)} {Tint(1)}
{
TValue *reg = R(2);
raviX__i_1 = ivalue(reg);
}
// EQii {Tint(1), 1 Kint(0)} {Tbool(0)}
{ raviX__i_0 = raviX__i_1 == 1LL; }
// CALL {T(0), Tbool(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(2);
 setbvalue(dst_reg, raviX__i_0);
}
 L->top = R(1) + 2;
{
 TValue *ra = R(1);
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
static int __ravifunc_3(lua_State *L) {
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
// NEWFARRAY {T(0)}
{
 TValue *ra = R(1);
 raviV_op_newarrayfloat(L, ci, ra);
base = ci->u.l.base;
}
// MOV {T(0)} {local(j, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(j, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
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
 const TValue *src_reg = R(1);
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
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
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
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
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
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "assert", 6));
 }
 f->upvalues = luaM_newvector(L, 2, Upvaldesc);
 f->sizeupvalues = 2;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // y
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = -1;
 f->upvalues[1].instack = 0;
 f->upvalues[1].idx = 0;
 f->upvalues[1].name = NULL; // _ENV
 f->upvalues[1].usertype = NULL;
 f->upvalues[1].ravi_type = 128;
 f->p = luaM_newvector(L, 1, Proto *);
 f->sizep = 1;
 for (int i = 0; i < 1; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_3;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
