"""Shared C++ diagnostic campaign in desktop window. Python 3 + Tk only."""
import ctypes as C
import sys
import tkinter as tk
from pathlib import Path
from time import perf_counter_ns

if len(sys.argv) != 2:
    raise SystemExit('Usage: python host/campaign.py /path/to/ae_campaign.dll (or .so/.dylib)')
lib = C.CDLL(str(Path(sys.argv[1]).resolve()))
lib.ae_campaign_command.argtypes = [C.c_int]
lib.ae_campaign_command.restype = None
lib.ae_campaign_tick.argtypes = [C.c_int]
lib.ae_campaign_tick.restype = None
lib.ae_campaign_status.argtypes = [C.POINTER(C.c_char), C.c_int]
lib.ae_campaign_status.restype = C.c_int
lib.ae_campaign_frame.argtypes = [C.POINTER(C.c_ubyte), C.c_int]
lib.ae_campaign_frame.restype = C.c_int
buf = (C.c_ubyte * (400 * 240 * 3))()
status = C.create_string_buffer(512)
root = tk.Tk()
root.title('Angel Engine 3DS v0.4.1 | DIAGNOSTIC / NOT ORIGINAL')
root.configure(bg='#10181f')
root.resizable(False, False)
view = tk.Label(root, bd=0, bg='#10181f')
view.pack()
info = tk.Label(root, font=('Courier', 10), justify='left', anchor='nw', bg='#10181f', fg='#9ce1bb', width=49, height=8)
info.pack(padx=8, pady=4)
buttons = tk.Frame(root, bg='#10181f')
buttons.pack(pady=(0, 8))

# Round absolute timestamps, so fractional milliseconds carry over to the next tick.
last_ms = perf_counter_ns() // 1_000_000
def advance():
    global last_ms
    now_ms = perf_counter_ns() // 1_000_000
    lib.ae_campaign_tick(now_ms - last_ms)
    last_ms = now_ms

def dispatch(command):
    advance()
    lib.ae_campaign_command(command)

commands = [('↑',1),('→',2),('↓',3),('←',4),('Confirm [A]',5),('Back [B]',6),('Tool [X]',7),('Anesthesia [Y]',8),('Fuse [F]',9),('Calibrate [C]',10),('Power [P]',11),('Holy [H]',12),('Discharge [D]',13),('Restart [N]',14)]
for i,(label,cmd) in enumerate(commands):
    tk.Button(buttons,text=label,width=13,command=lambda c=cmd:dispatch(c)).grid(row=i//3,column=i%3,sticky='ew',padx=2,pady=2)
keymap = dict(up=1,right=2,down=3,left=4,a=5,space=5,b=6,x=7,y=8,f=9,c=10,p=11,h=12,d=13,n=14)
def key(e):
    k=e.keysym.lower()
    if k=='escape': root.destroy()
    elif k in keymap: dispatch(keymap[k])
root.bind('<KeyPress>',key)
previous=''; frame_no=0
def tick():
    global previous,frame_no
    advance()
    lib.ae_campaign_status(status,len(status));s=status.value.decode('ascii')
    if s!=previous:info.configure(text=s);previous=s
    if frame_no%2==0:
        lib.ae_campaign_frame(buf,len(buf))
        img=tk.PhotoImage(data=b'P6\n400 240\n255\n'+bytes(buf),format='PPM');view.configure(image=img);view.image=img
    frame_no+=1;root.after(20,tick)
tick()
root.mainloop()
