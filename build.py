#!/usr/bin/env python3
"""Build Windows x64 PE using GNU GCC/binutils on Linux, no external libraries."""
from pathlib import Path
import os, tempfile, subprocess, struct, sys
ROOT=Path(__file__).resolve().parent
BASE=0x140000000
DLLS={
'KERNEL32.dll':'GetEnvironmentVariableW GetFileAttributesW CreateDirectoryW CreateProcessW CreateJobObjectW SetInformationJobObject AssignProcessToJobObject ResumeThread WaitForSingleObject TerminateProcess CloseHandle ExitProcess Sleep'.split(),
'USER32.dll':['MessageBoxW'],
'WS2_32.dll':'WSAStartup WSACleanup socket bind listen accept select setsockopt recv send closesocket'.split()
}
def run(*a): subprocess.run(a,check=True)
def align(n,a): return (n+a-1)//a*a
def p16(n):return struct.pack('<H',n)
def p32(n):return struct.pack('<I',n)
def p64(n):return struct.pack('<Q',n)
def build(output):
 with tempfile.TemporaryDirectory() as td:
  t=Path(td);os.chdir(t)
  asm=['.section .rodata,"a"','.global html_start,html_end','html_start:',f'.incbin "{ROOT / "index.html"}"','html_end:','.section .idata,"aw"','.zero 4096']
  for i,names in enumerate(DLLS.values()):
   asm+= [f'.global iat_{i}',f'iat_{i}:']
   for name in names:asm+= [f'.global {name}',f'{name}:','.quad 0']
   asm+=['.quad 0']
  Path('data.S').write_text('\n'.join(asm)+'\n')
  Path('link.ld').write_text('''ENTRY(entry)
SECTIONS {
 . = 0x140001000;
 .text : { *(.text*) }
 . = ALIGN(0x1000); .rodata : { *(.rodata*) }
 . = ALIGN(0x1000); .data : { *(.data*) *(.bss*) *(COMMON) BYTE(0) }
 . = ALIGN(0x1000); .idata : { *(.idata) }
 /DISCARD/ : { *(.eh_frame*) *(.note*) *(.comment*) }
}''')
  run('gcc','-c',str(ROOT/'launcher.c'),'-o','code.o','-Os','-m64','-mabi=ms','-mno-red-zone','-fshort-wchar','-ffreestanding','-fno-builtin','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fpie')
  run('gcc','-c','data.S','-o','data.o')
  run('ld','-o','app.elf','-T','link.ld','code.o','data.o')
  nm=subprocess.check_output(['nm','-n','app.elf'],text=True); syms={a[2]:int(a[0],16)-BASE for l in nm.splitlines() if len(a:=l.split())==3}
  sections=[]
  dumped=subprocess.check_output(['objdump','-h','app.elf'],text=True)
  for l in dumped.splitlines():
   a=l.split()
   if len(a)>5 and a[1] in ('.text','.rodata','.data','.idata'):
    name=a[1];rva=int(a[3],16)-BASE
    run('objcopy','--dump-section',name+'='+name[1:]+'.bin','app.elf')
    b=bytearray(Path(name[1:]+'.bin').read_bytes())
    sections.append([name,rva,b,{'.text':0x60000020,'.rodata':0x40000040,'.data':0xc0000040,'.idata':0xc0000040}[name]])
  idir=next(s for s in sections if s[0]=='.idata');rva=idir[1];b=idir[2]
  pos=(len(DLLS)+1)*20
  def put(data,alignment=1):
   nonlocal pos
   pos=align(pos,alignment);a=pos;b[a:a+len(data)]=data;pos+=len(data);return a+rva
  for i,(dll,names) in enumerate(DLLS.items()):
   dll_rva=put(dll.encode()+b'\0')
   hints=[put(b'\0\0'+name.encode()+b'\0',2) for name in names]
   lookup=put(b''.join(p64(x) for x in hints+[0]),8)
   iat=syms['iat_'+str(i)]
   for j,h in enumerate(hints):struct.pack_into('<Q',b,iat-rva+j*8,h)
   struct.pack_into('<IIIII',b,i*20,lookup,0,0,dll_rva,iat)
  assert pos<4096
  reloc_rva=align(rva+len(b),4096)
  sections.append(['.reloc',reloc_rva,bytearray(struct.pack('<IIHH',0x1000,12,0,0)),0x42000040])
  header_size=align(0x80+4+20+240+40*len(sections),512)
  raw=header_size
  dos=bytearray(0x80);dos[:2]=b'MZ';struct.pack_into('<I',dos,0x3c,0x80)
  hdr=dos+b'PE\0\0'+struct.pack('<HHIIIHH',0x8664,len(sections),0,0,0,240,0x22)
  opt=bytearray(240)
  struct.pack_into('<HBBIIIIIQIIHHHHHHIIIIHHQQQQII',opt,0,
    0x20b,1,0,align(len(sections[0][2]),512),sum(align(len(s[2]),512) for s in sections[1:]),0,syms['entry'],0x1000,BASE,4096,512,6,0,0,0,6,0,0,align(reloc_rva+12,4096),header_size,0,2,0x8160,0x100000,0x1000,0x100000,0x1000,0,16)
  struct.pack_into('<II',opt,112+8,rva,(len(DLLS)+1)*20)
  struct.pack_into('<II',opt,112+5*8,reloc_rva,12)
  struct.pack_into('<II',opt,112+12*8,syms['iat_0'],sum((len(n)+1)*8 for n in DLLS.values()))
  hdr+=opt
  payload=bytearray()
  for name,va,data,flags in sections:
   n=align(len(data),512)
   hdr+=struct.pack('<8sIIIIIIHHI',name.encode(),len(data),va,n,raw,0,0,0,0,flags)
   payload+=data+b'\0'*(n-len(data));raw+=n
  output.write_bytes(hdr+b'\0'*(header_size-len(hdr))+payload)

if __name__=='__main__':
 output=Path(sys.argv[1] if len(sys.argv)>1 else 'PawDayShop.exe').resolve()
 build(output)
 print(output)
