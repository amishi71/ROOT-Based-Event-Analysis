import csv, os
src = "/Volumes/HP P500/ROOT-Analysis-Data/MuRun2010B_0.csv"
dst = "/Volumes/HP P500/ROOT-Analysis-Data/MuRun2010B_clean.csv"
with open(src) as f, open(dst, 'w', newline='') as out:
    r, w = csv.reader(f), csv.writer(out)
    header = next(r)
    keep = [0,1,3,4,5,6,7,8,9,10,12,13,14,15,16,17,18,19,20]
    w.writerow([header[i] for i in keep])
    for row in r: w.writerow([row[i] for i in keep])
print("Done")
