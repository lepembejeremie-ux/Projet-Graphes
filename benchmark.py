import argparse, csv, subprocess, pathlib, platform
p=argparse.ArgumentParser(); p.add_argument('--exe',default='./sokoban_cli');p.add_argument('--nodes',type=int,default=150000);p.add_argument('--seconds',type=float,default=5);p.add_argument('--output',default='docs/benchmark.csv');a=p.parse_args()
levels=sorted(pathlib.Path('levels').glob('*.txt'))
configs=[(x,m) for x in ('brute','bfs','dfs') for m in ('none','static')]+[('greedy','static'),('astar','static'),('greedy','dynamic')]
with open(a.output,'w',newline='',encoding='utf-8') as f:
 w=csv.writer(f);w.writerow(['level','algorithm','pruning','status','seconds','peak_RSS_MiB','explored','generated','pruned','peak_frontier','moves','path'])
 for l in levels:
  for algo,mode in configs:
   result=subprocess.run([a.exe,str(l),algo,mode,str(a.nodes),str(a.seconds)],check=True,capture_output=True,text=True)
   w.writerow([l.stem,algo,mode]+next(csv.reader([result.stdout.strip()])))
   f.flush()
print(platform.platform(), 'completed',len(levels)*len(configs),'runs')
