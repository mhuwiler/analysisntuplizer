#!/usr/bin/env python

import pandas as pd
import ROOT
import numpy as np
import array
import h5py
from argparse import ArgumentParser


parser = ArgumentParser(description="CheckFiles")
parser.add_argument('file', action="store", type=str, help="Input file to be converted")
parser.add_argument("-o", "--outfile", dest="outfile", action="store", type=str, default="Converted.h5", help="Name of output file")
parser.add_argument("-v", "--verbose", dest="verbose", action="store_true", default=False, help="Turn on debug output")
parser.add_argument("--force", dest="force", action="store_true", default=False, help="Turn on debug output") # not yet effective
parser.add_argument('-b', "--batch", dest="batch", action="store_true", default=False, help="Turn on debug output") # not yet effective
parser.add_argument("-n", "--maxentires", dest="maxentries", action="store", type=int, default=-1, help="Number of events to process")
parser.add_argument("--numpoints", dest="numpoints", action="store", type=int, default=20, help="Maximum umber of tracks per event")
parser.add_argument("--numvariables", dest="numvariables", action="store", type=int, default=4, help="Number of variables")


options = parser.parse_args()

file = ROOT.TFile.Open(options.file, "r")
tree = file.Get("ntuplizer/tree")

frame = ROOT.RDataFrame(tree)
numEvents = frame.Count().GetValue()
print(numEvents)

variables = ["PT_Vector", "Eta_Vector", "Phi_Vector", "Charge", "PID_Vector", "Random"]

dictionary = { 0: ["Eta_Vector", "eta"], 1 : ["Phi_Vector", "phi"], 2 : ["PT_Vector", "pt"], 3 : ["Charge", "charge"]}

data = frame.AsNumpy(variables)


numevents =tree.GetEntries() if (options.maxentries < 0) else  min(options.maxentries, tree.GetEntries())
numpoints = options.numpoints
numvariables = options.numvariables

#candlesize = 1
#tracksize = numpoints-candlesize

# initializing the new datasets 
data_tracks = np.zeros((numevents, numpoints, numvariables))
label = np.zeros((numevents, numpoints))

print("!!!Data = ", data["PT_Vector"].shape)
print(data["Random"].size)

for i in range(data["Random"].size):
  print("================", i, "======================")
  random = np.asarray(data["Random"][i])
  
  
  if (random.size == 0):
    continue

  pti = np.asarray(data["PT_Vector"][i])
  etai = np.asarray(data["Eta_Vector"][i])
  phii = np.asarray(data["Phi_Vector"][i])
  chargei = np.asarray(data["Charge"][i])
  truth_label = np.asarray(data["PID_Vector"][i])
  
  size = min(random.size, 20)

  for j in range(size):
    if (random[j] < 8): #train = <8, test = >3, evaluation = <4 und >7
      continue 

    #for key in dictionary:
      #print(dictionary[key][1])
      #if (dictionary[key][1] == 'pt'):
        #print(key_array[j])
    
    data_tracks[i, j, 2] = np.log(pti[j])
    data_tracks[i, j, 0] = etai[j]
    data_tracks[i, j, 1] = phii[j]
    data_tracks[i, j, 3] = chargei[j]
    if (abs(truth_label[j]) == 211):
      label[i, j] = 2
    elif (abs(truth_label[j]) == 321):
      label[i, j] = 3
    elif (abs(truth_label[j]) == 2212):
      label[i, j] = 4
    else:
      label[i, j] = 0
     
  if (i%100 == 0): print ("Processing entry {}".format(i))
  track = data_tracks[i]
  boolean = np.all(data_tracks[i] == 0, axis=1)
  print(boolean)
  data_tracks[i] = data_tracks[i][~np.all(data_tracks[i] == 0, axis=1)]
  #print(data_tracks[i, :, :])
print(label[:10, 0])
print("!!!finished the numEvents")

#finaldata = np.concatenate((data_muon,data_tracks),axis=1).tolist()
#finallabel = np.concatenate((label_muon,label),axis=1).tolist()

'''
if np.any(np.isnan(finaldata)): 
    print ("Warning! data contains NaN.")
    finaldata = np.nan_to_num(finaldata)
if np.any(np.isnan(finallabel)):
    print("NaN in label!")
if np.any(np.isinf(finallabel)):
    print("infinity in label!")
    
finaldata = np.float32(finaldata)
finallabel = np.float32(finallabel)

print "There is Nan in the data",  np.any(np.isnan(finaldata))
print "There is infinity in the data",  np.any(np.isinf(finaldata))
print "type of finaldata", (np.finfo(finaldata[0][2][0])).dtype
print "type of finallabel", (np.finfo(finallabel[0][2])).dtype

# Now write it to an h5 file 
with h5py.File(options.outfile, "w") as f: 
	f.create_dataset('data', data=finaldata)
	f.create_dataset('label', data=finallabel)
 '''