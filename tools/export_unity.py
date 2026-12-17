#!/usr/bin/env python3
"""Export selected locally owned Unity media. No decryption or DRM bypass."""
import argparse, csv, hashlib, pathlib

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('data',type=pathlib.Path);p.add_argument('output',type=pathlib.Path)
    p.add_argument('--types',nargs='+',default=['Texture2D','Sprite','AudioClip','Font','TextAsset','Shader'])
    a=p.parse_args(); import UnityPy
    a.output.mkdir(parents=True,exist_ok=True)
    env=UnityPy.load(str(a.data))
    with (a.output/'manifest.csv').open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f);w.writerow(['source','path_id','type','name','output','status'])
        for o in env.objects:
            kind=o.type.name
            if kind not in a.types:continue
            source=o.assets_file.name; name=''; paths=[]; status='ok'
            stem=hashlib.sha256(source.encode()).hexdigest()[:16]+'_'+str(o.path_id)
            try:
                d=o.read(); name=getattr(d,'m_Name','')
                def save(ext, payload, suffix=''):
                    dest=a.output/(stem+suffix+ext);dest.write_bytes(payload);paths.append(dest.name)
                if kind in ('Texture2D','Sprite'):
                    dest=a.output/(stem+'.png');d.image.save(dest);paths.append(dest.name)
                elif kind=='AudioClip':
                    for i,payload in enumerate(d.samples.values()):save('.wav',payload,'_'+str(i))
                elif kind=='Font':
                    payload=bytes(d.m_FontData)
                    if payload: save('.otf' if payload.startswith(b'OTTO') else '.ttf',payload)
                elif kind=='TextAsset':
                    payload=d.m_Script
                    save('.txt',payload.encode('utf-8','surrogateescape') if isinstance(payload,str) else bytes(payload))
                elif kind=='Shader':save('.txt',d.export().encode('utf-8'))
                else: status='unsupported: inspect with AssetRipper'
                if not paths and status=='ok':status='empty or unsupported payload'
            except Exception as e: status=f'{type(e).__name__}: {e}'
            w.writerow([source,o.path_id,kind,name,';'.join(paths),status])
if __name__=='__main__':main()
