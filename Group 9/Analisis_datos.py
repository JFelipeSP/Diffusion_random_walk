#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Tue Apr  2 21:53:39 2024

@author: julian
"""

import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
import pandas as pd

pd_100=pd.read_csv('datos_100.txt', sep='\t',header=None)#, index_col=0)
pd_100.columns=['iteración','entropía']
pd_100['tamaño']=100
pd_140=pd.read_csv('datos_140.txt', sep='\t',header=None)#,index_col=0)
pd_140.columns=['iteración','entropía']
pd_140['tamaño']=140
pd_180=pd.read_csv('datos_180.txt', sep='\t',header=None)#,index_col=0)
pd_180.columns=['iteración','entropía']
pd_180['tamaño']=180
pd_220=pd.read_csv('datos_220.txt', sep='\t',header=None)#,index_col=0)
pd_220.columns=['iteración','entropía']
pd_220['tamaño']=220
pd_260=pd.read_csv('datos_260.txt', sep='\t',header=None)#,index_col=0)
pd_260.columns=['iteración','entropía']
pd_260['tamaño']=260

df=pd.concat([pd_100,pd_140,pd_180,pd_220,pd_260],axis=0)
sns.lineplot(data=df,x='iteración',y='entropía', hue='tamaño')
plt.title('Varia')
#sns.lineplot(pd_100,label='100')
#sns.lineplot(pd_140,label='140')
#sns.lineplot(pd_180,label='180')
l=[]
for m in [pd_100,pd_140,pd_180,pd_220,pd_260]:
    i=2
    j=1
    k=500
    while abs((i-j)/i)>1e-5:
        j=m['entropía'][k]
        i=m['entropía'][k+100]
        k+=1
    l.append(k)

size=[100,140,180,220,260]
plt.figure()
sns.regplot(x=[100,140,180,220,260],y=l,order=2)
plt.xlabel('Tamaño caja')
plt.ylabel('tiempo de estancamiento')
plt.title('Ajuste de curva para tiempo de estancamiento')
