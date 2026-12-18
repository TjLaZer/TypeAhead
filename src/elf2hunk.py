import sys,struct
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
f=ELFFile(open(sys.argv[1],'rb'))
text=f.get_section_by_name('.text')
data=bytearray(text.data())
# include NOBITS tail
size=text['sh_size']
if len(data)<size: data+=bytes(size-len(data))
relocs=[]
for s in f.iter_sections():
    if isinstance(s,RelocationSection) and s.name in ('.rela.text','.rel.text'):
        for r in s.iter_relocations():
            t=r['r_info_type']
            if t==1: relocs.append(r['r_offset'])          # R_68K_32
            elif t in (4,5,6,0): pass                      # PC rel / none
            else: sys.exit('unsupported reloc type %d at %x'%(t,r['r_offset']))
while len(data)%4: data.append(0)
n=len(data)//4
out=struct.pack('>IIIIII',0x3f3,0,1,0,0,n)+struct.pack('>II',0x3e9,n)+bytes(data)
if relocs:
    relocs=sorted(set(relocs))
    out+=struct.pack('>III',0x3ec,len(relocs),0)+b''.join(struct.pack('>I',o) for o in relocs)+struct.pack('>I',0)
out+=struct.pack('>I',0x3f2)
open(sys.argv[2],'wb').write(out)
print(sys.argv[2],len(out),'bytes',len(relocs),'relocs')
