import numpy as np
import matplotlib.pyplot as plt
import csv

f = csv.reader(open("/Users/georg/Documents/infa/laba_sort/lab2/data.csv"))
lines = [[float(x) for x in line[:-1]] for line in f]
print(len(lines))
x1, y_f, y_df, y_if, x_nrects, y_integr = lines

print(len(x1), len(y_f), len(y_df), len(y_if), len(x_nrects), len(y_integr))


plt.plot(x1, y_f, label='sin(x)')
plt.plot(x1, y_df, label='cos(x)')
plt.plot(x1, y_if, label='-cos(x)')
plt.legend()
plt.show()

plt.plot(np.log(x_nrects), y_integr, label='Square under sin(x) from 0 to π')
plt.legend()
plt.show()  

plt.plot(np.log(x_nrects[80000:]), y_integr[80000:], label='Square under sin(x) from 0 to π')
plt.legend()
plt.show()
