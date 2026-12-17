"""Native C++ reference renderer in a desktop Tk window; not a 3DS emulator."""
import ctypes as C
import sys
import tkinter as tk
from pathlib import Path
from time import perf_counter
if len(sys.argv)!=2:
    raise SystemExit('Usage: python host/viewer.py /path/to/ae_host.dll (or .so/.dylib)')
lib=C.CDLL(str(Path(sys.argv[1]).resolve()))
lib.ae_frame.argtypes=[C.c_int]*4+[C.c_float,C.POINTER(C.c_ubyte),C.c_int]
lib.ae_frame.restype=C.c_int
buf=(C.c_ubyte*(400*240*3))()
root=tk.Tk();root.title('Angel Engine 3DS | synthetic 3D probe')
root.resizable(False,False)
canvas=tk.Label(root);canvas.pack()
panel=tk.Frame(root,width=320,height=240,bg='#172222');panel.pack();panel.pack_propagate(False)
status=tk.Label(panel,text='Native reference (not emulator)',fg='white',bg='#172222');status.pack(pady=12)
tk.Label(panel,text='← → Camera\nQ / E Arm horizontal\n↑ ↓ Arm vertical\nB Reset',fg='white',bg='#172222',justify='left').pack()
keys=set();reset=False;last=perf_counter()
def press(e):
    global reset
    key=e.keysym.lower();keys.add(key)
    if key=='b':reset=True
    if key=='escape':root.destroy()
def release(e):keys.discard(e.keysym.lower())
root.bind('<KeyPress>',press);root.bind('<KeyRelease>',release);root.bind('<FocusOut>',lambda _: keys.clear())
def tick():
    global last,reset
    now=perf_counter();dt=now-last;last=now
    count=lib.ae_frame(int('right'in keys)-int('left'in keys),int('e'in keys)-int('q'in keys),int('up'in keys)-int('down'in keys),int(reset),dt,buf,len(buf));reset=False
    img=tk.PhotoImage(data=b'P6\n400 240\n255\n'+bytes(buf),format='PPM');canvas.configure(image=img);canvas.image=img
    status.configure(text=f'Reference | {count} triangles')
    root.after(33,tick)
tick();root.mainloop()
