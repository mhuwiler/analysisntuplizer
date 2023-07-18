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

ROOT.gInterpreter.Declare("""
    int ExtractRandom(std::vector<int> random)
   {
           assert(random.size()==1); 
           return random.at(0); 
    }
""")

filteredframe = frame.Define("rand", "Random[0]").Filter("rand<4")  # test: <4, train: >7, eval: >3 und <8

data = filteredframe.AsNumpy(variables)


numevents = filteredframe.Count().GetValue() if (options.maxentries < 0) else  min(options.maxentries, filteredframe.Count().GetValue())
numpoints = options.numpoints
numvariables = options.numvariables

#candlesize = 1
#tracksize = numpoints-candlesize

# initializing the new datasets 
data_tracks = np.zeros((numevents, numpoints, numvariables))
label = np.zeros((numevents, numpoints))

print("!!!Data = ", data["PT_Vector"].shape)
print(data["Random"].shape)
print (numevents)


for i in range(numevents):
  #print("================", i, "======================")
  random = np.asarray(data["Random"][i])
  pt = np.asarray(data["PT_Vector"][i])
  
  if (pt.size == 0):
    continue
  
  size = min(pt.size, numpoints)
  
  for key in dictionary:
    key_array = np.asarray(data[dictionary[key][0]][i])
    
    #print(key_array)
    
    #if (key == 2):
      #data_tracks[i, :, 2] = np.log(key_array[:size])
    #else:
    data_tracks[i, :, key] = key_array[:size]
  
  truth_label = np.asarray(data["PID_Vector"][i])
  
  for j in range(size):
    if (abs(truth_label[j]) == 211):
      label[i, j] = 1
    elif (abs(truth_label[j]) == 321):
      label[i, j] = 2
    elif (abs(truth_label[j]) == 2212):
      label[i, j] = 3
    else:
      label[i, j] = 0 
     
  #if (i%100 == 0): print ("Processing entry {}".format(i))
print("!!!finished the numEvents")

finaldata = np.float32(data_tracks)
finallabel = np.float32(label)

#do checks if data is clean
if np.any(np.isnan(finaldata)): 
    print ("Warning! data contains NaN.")
    finaldata = np.nan_to_num(finaldata)
if np.any(np.isnan(finallabel)):
    print("NaN in label!")
if np.any(np.isinf(finallabel)):
    print("infinity in label!")

print "There is Nan in the data",  np.any(np.isnan(finaldata))
print "There is infinity in the data",  np.any(np.isinf(finaldata))
print "type of finaldata", (np.finfo(finaldata[0][2][0])).dtype
print "type of finallabel", (np.finfo(finallabel[0][2])).dtype
#print "hello"

#print(finaldata)

# Now write it to an h5 file 
with h5py.File(options.outfile, "w") as f: 
	f.create_dataset('data', data=finaldata)
	f.create_dataset('label', data=finallabel)
