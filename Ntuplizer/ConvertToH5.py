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
parser.add_argument("--numvariables", dest="numvariables", action="store", type=int, default=13, help="Number of variables")


options = parser.parse_args()

file = ROOT.TFile.Open(options.file, "r")
tree = file.Get("ntuplizer/tree")

frame = ROOT.RDataFrame(tree)
numEvents = frame.Count().GetValue()
print(numEvents)

variables = ["PT_Vector", "Eta_Vector", "Phi_Vector", "Charge", "DOCA" , "DOCA2D", "DOCAE", "DOCA2DE", "DZ", "NearDZ", "PvAssoQuality", "PID_Vector", "ConstOfJet", "Random"]

dictionary = { 0: ["Eta_Vector", "eta"], 1 : ["Phi_Vector", "phi"], 2 : ["PT_Vector", "pt"], 3 : ["Charge", "charge"], 4 : ["PvAssoQuality", "PvAssoQuality"], 5 : ["DOCA", "doca"], 6 : ["DOCA2D", "doca2d"], 7 : ["DOCAE", "docae"], 8 :  ["DOCA2DE", "doca2de"], 9 : ["DZ", "dz"], 10 : ["NearDZ", "neardz"]}

data = frame.AsNumpy(variables)


numevents =tree.GetEntries() if (options.maxentries < 0) else  min(options.maxentries, tree.GetEntries())
numpoints = options.numpoints
numvariables = options.numvariables

candlesize = 1
tracksize = numpoints-candlesize

# initializing the new datasets 
data_tracks = np.zeros((numevents, tracksize, numvariables))
data_muon = np.zeros((numevents, candlesize, numvariables))
label = np.zeros((numevents, tracksize))
label_muon = 1*np.ones((numevents, candlesize))

#for every event
for i in range(numEvents):
  #print("-----------------", i, "-------------------")
  # filter the constituents: only keep the constituents of the 0th jet
  Jet_0 = (np.asarray(data["ConstOfJet"][i]) == 0)*1
  Jet_0_Size = (Jet_0[Jet_0 != 0]).size
  random = np.asarray(data["Random"][i])
  random_size = random.size
  if (random.size == 0):
    continue
  if (random[0] <8): #train = <8, test = >3, evaluation = <4 und >7
    continue
  else:
    #for every characteristic and only for 0th jet constituents
    for key in dictionary: 
      #print("!!! key", key)
      #print "Dictionary[key][0]", dictionary[key][0]
      #print("!!! Dictionary[key][1]", dictionary[key][1])
      #print("!!! Data trackpt i = ", np.asarray(data[dictionary[key][0]][i])[:10])
      key_array = np.asarray(data[dictionary[key][0]][i])[0:Jet_0_Size]
      print("key_array size", key_array.size)
      size = min(key_array.size, tracksize)
      #if (dictionary[key][1] == 'neardz'):
        #print(np.asarray(key_array, "f")[0:size])
      #take the log of the "pt value" which would otherwise be e^pt
      if (dictionary[key][1] == 'pt'):
        data_tracks[i, 0:size, 2] = np.float32(np.log(np.asarray(key_array, "f"))[0:size])
      else:
        data_tracks[i, 0:size, key ] = np.float32(np.asarray(key_array, "f")[0:size])
      #print ("finished ordering constituents")
      
    # add the truth information to the array
    truth_label = np.asarray(data["PID_Vector"][i])[0:size]
    number = -1
    for j in truth_label:
      number = number+1
      #print ("number = ", number)
      if (abs(j) == 211):
        label[i, number] = 2
      elif (abs(j) == 321):
        label[i, number] = 3
      elif (abs(j) == 2212):
        label[i, number] = 4
      else:
        label[i, number] = 0
        #print ("Different Particle: ", j)
        #print ("charge = ", np.asarray(data["Charge"][i])[number])
  
    if (i%100 == 0): print ("Processing entry {}".format(i))
  '''
  truth_label = np.asarray(data["PID_Vector"][i])[0:size]
  boolean = (abs(truth_label) == 211)*1
  label[i, 0:size] = boolean
  print("label", label)
'''
print("!!!finished the numEvents")
finaldata = np.concatenate((data_muon,data_tracks),axis=1).tolist()
finallabel = np.concatenate((label_muon,label),axis=1).tolist()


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

