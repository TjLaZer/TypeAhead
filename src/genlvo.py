# generate inline LVO stubs: name, ret, base, lvo, [(type,argname,reg)]
calls = [
 ('exec','APTR','OpenLibrary',-552,[('CONST_STRPTR','name','a1'),('ULONG','ver','d0')]),
 ('exec','void','CloseLibrary',-414,[('APTR','lib','a1')]),
 ('exec','APTR','FindTask',-294,[('CONST_STRPTR','name','a1')]),
 ('exec','LONG','AllocSignal',-330,[('LONG','sig','d0')]),
 ('exec','void','FreeSignal',-336,[('LONG','sig','d0')]),
 ('exec','void','Signal',-324,[('APTR','task','a1'),('ULONG','sigs','d0')]),
 ('exec','ULONG','Wait',-318,[('ULONG','sigs','d0')]),
 ('exec','ULONG','SetSignal',-306,[('ULONG','newsig','d0'),('ULONG','mask','d1')]),
 ('exec','APTR','CreateMsgPort',-666,[]),
 ('exec','void','DeleteMsgPort',-672,[('APTR','port','a0')]),
 ('exec','APTR','GetMsg',-372,[('APTR','port','a0')]),
 ('exec','void','PutMsg',-366,[('APTR','port','a0'),('APTR','msg','a1')]),
 ('exec','void','ReplyMsg',-378,[('APTR','msg','a1')]),
 ('exec','APTR','WaitPort',-384,[('APTR','port','a0')]),
 ('exec','APTR','CreateIORequest',-654,[('APTR','port','a0'),('ULONG','size','d0')]),
 ('exec','void','DeleteIORequest',-660,[('APTR','io','a0')]),
 ('exec','LONG','OpenDevice',-444,[('CONST_STRPTR','name','a0'),('ULONG','unit','d0'),('APTR','io','a1'),('ULONG','flags','d1')]),
 ('exec','void','CloseDevice',-450,[('APTR','io','a1')]),
 ('exec','LONG','DoIO',-456,[('APTR','io','a1')]),
 ('exec','void','Forbid',-132,[]),
 ('exec','void','Permit',-138,[]),
 ('exec','APTR','FindPort',-390,[('CONST_STRPTR','name','a1')]),
 ('exec','void','AddPort',-354,[('APTR','port','a1')]),
 ('exec','void','RemPort',-360,[('APTR','port','a1')]),
 ('exec','APTR','AllocVec',-684,[('ULONG','size','d0'),('ULONG','req','d1')]),
 ('exec','void','FreeVec',-690,[('APTR','mem','a1')]),
 ('exec','void','AddTail',-246,[('APTR','list','a0'),('APTR','node','a1')]),
 ('exec','void','Remove',-252,[('APTR','node','a1')]),
 ('exec','APTR','SetFunction',-420,[('APTR','lib','a1'),('LONG','off','a0'),('APTR','fn','d0')]),
 ('exec','void','CacheClearU',-636,[]),
 ('exec','APTR','FindResident',-96,[('CONST_STRPTR','name','a1')]),
 ('wb','LONG','WorkbenchControlA',-108,[('CONST_STRPTR','name','a0'),('APTR','tags','a1')]),
 ('wb','void','StartWorkbench',-42,[('ULONG','flags','d0'),('ULONG','path','d1')]),
 ('asl','APTR','AllocAslRequest',-48,[('ULONG','type','d0'),('APTR','tags','a0')]),
 ('asl','void','FreeAslRequest',-54,[('APTR','req','a0')]),
 ('asl','BOOL','AslRequest',-60,[('APTR','req','a0'),('APTR','tags','a1')]),
 ('timer','void','GetSysTime',-66,[('APTR','tv','a0')]),
 ('keymap','WORD','MapRawKey',-42,[('APTR','ie','a0'),('STRPTR','buf','a1'),('LONG','len','d1'),('APTR','km','a2')]),
 ('dos','LONG','PutStr',-948,[('CONST_STRPTR','s','d1')]),
 ('dos','LONG','Execute',-222,[('CONST_STRPTR','c','d1'),('APTR','i','d2'),('APTR','o','d3')]),
 ('dos','APTR','CurrentDir',-126,[('APTR','l','d1')]),
 ('icon','APTR','GetDiskObject',-78,[('CONST_STRPTR','n','a0')]),
 ('icon','void','FreeDiskObject',-90,[('APTR','d','a0')]),
 ('icon','STRPTR','FindToolType',-96,[('APTR','t','a0'),('CONST_STRPTR','n','a1')]),
 ('dos','APTR','LoadSeg',-150,[('CONST_STRPTR','n','d1')]),
 ('exec','APTR','InitResident',-102,[('APTR','rt','a1'),('APTR','seg','d1')]),
 ('exec','void','Enqueue',-270,[('APTR','list','a0'),('APTR','node','a1')]),
 ('dos','void','Delay',-198,[('LONG','t','d1')]),
 ('dos','APTR','Open',-30,[('CONST_STRPTR','n','d1'),('LONG','m','d2')]),
 ('dos','LONG','Read',-42,[('APTR','f','d1'),('APTR','b','d2'),('LONG','l','d3')]),
 ('dos','LONG','Close',-36,[('APTR','f','d1')]),
 ('dos','LONG','Write',-48,[('APTR','f','d1'),('APTR','b','d2'),('LONG','l','d3')]),
 ('dos','APTR','ReadArgs',-798,[('CONST_STRPTR','t','d1'),('APTR','a','d2'),('APTR','r','d3')]),
 ('dos','void','FreeArgs',-858,[('APTR','r','d1')]),
 ('intuition','ULONG','LockIBase',-414,[('ULONG','v','d0')]),
 ('intuition','void','UnlockIBase',-420,[('ULONG','l','a0')]),
]
scratch={'d0','d1','a0','a1'}
out=['/* generated */']
for base,ret,name,lvo,args in calls:
    sig=', '.join(f'{t} {n}' for t,n,r in args) or 'void'
    body=[f'static inline {ret} {name}({sig}) {{']
    regs=[r for _,_,r in args]
    for t,n,r in args: body.append(f'  register {t} _{n} __asm__("{r}") = {n};')
    outs=[]; ins=[f'"r"({base}Base)']
    if 'd0' not in regs: body.append('  register ULONG _d0 __asm__("d0") = 0;'); outs.append('"+r"(_d0)')
    for t,n,r in args:
        if r in scratch: outs.append(f'"+r"(_{n})')
        else: ins.append(f'"r"(_{n})')
    clob=[r for r in ['d1','a0','a1'] if r not in regs]
    clob=[f'"{c}"' for c in clob]+['"cc"','"memory"']
    nb=len(outs)
    body.append(f'  __asm__ volatile("move.l %%a6,-(%%sp)\\n\\tmove.l %{nb},%%a6\\n\\tjsr {lvo}(%%a6)\\n\\tmove.l (%%sp)+,%%a6" : {", ".join(outs)} : {", ".join(ins)} : {", ".join(clob)});')
    if ret!='void':
        d0n = '_d0' if 'd0' not in regs else '_'+[n for t,n,r in args if r=='d0'][0]
        body.append(f'  return ({ret}){d0n};')
    body.append('}')
    out+=body
open('lvo.h','w').write('\n'.join(out)+'\n')
