#!/usr/bin/env python3
"""Read local Unity assets and export an inventory, without copying proprietary content."""
import argparse, csv, pathlib

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('data',type=pathlib.Path);p.add_argument('output',type=pathlib.Path)
    a=p.parse_args()
    import UnityPy
    env=UnityPy.load(str(a.data))
    with a.output.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f);w.writerow(['asset_file','path_id','type','name','status'])
        for o in env.objects:
            name=''; status='ok'
            try:
                # peek_name avoids decoding large texture/audio payloads.
                name=o.peek_name() or ''
            except Exception as e: status=type(e).__name__
            w.writerow([o.assets_file.name,o.path_id,o.type.name,name,status])
    print(f'Inventory saved to {a.output}')
if __name__=='__main__':main()
