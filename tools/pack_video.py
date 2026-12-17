#!/usr/bin/env python3
"""Convert a locally supplied video to fixed-size GPU-native ETC1 frames."""
import argparse
import pathlib
import shutil
import struct
import subprocess
import tempfile

FRAME_BYTES = 65536

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input', type=pathlib.Path)
    p.add_argument('output', type=pathlib.Path)
    p.add_argument('--fps', type=int, choices=[15,20], default=15)
    p.add_argument('--quality', choices=['low','medium','high'], default='medium')
    args = p.parse_args()
    for cmd in ('ffmpeg','tex3ds'):
        if not shutil.which(cmd): p.error(f'{cmd} not found on PATH')
    args.output.parent.mkdir(parents=True,exist_ok=True)
    tmp_out = args.output.with_suffix(args.output.suffix+'.tmp')
    try:
        with tempfile.TemporaryDirectory() as d:
            folder = pathlib.Path(d)
            # Preserve aspect ratio via letterbox at native display size, then stretch texture.
            subprocess.run(['ffmpeg','-hide_banner','-loglevel','error','-i',str(args.input),
                            '-an','-vf',f'fps={args.fps},scale=400:240:force_original_aspect_ratio=decrease,pad=400:240:(ow-iw)/2:(oh-ih)/2,scale=512:256,setsar=1,format=rgb24',
                            str(folder/'%08d.png')],check=True)
            frames=sorted(folder.glob('*.png'))
            if not frames or 24+len(frames)*FRAME_BYTES>0x7fffffff: raise ValueError('invalid clip length')
            raw=folder/'frame.bin'
            with tmp_out.open('wb') as out:
                out.write(struct.pack('<4s5I',b'AEV1',512,256,args.fps,len(frames),FRAME_BYTES))
                for frame in frames:
                    subprocess.run(['tex3ds','-f','etc1','-q',args.quality,'-r','-o',str(raw),str(frame)],check=True)
                    data=raw.read_bytes()
                    if len(data)!=FRAME_BYTES: raise ValueError(f'Unexpected ETC1 size: {len(data)}')
                    out.write(data)
            tmp_out.replace(args.output)
    finally:
        tmp_out.unlink(missing_ok=True)
    print(f'{len(frames)} frames; {args.output.stat().st_size} bytes')
if __name__=='__main__': main()
