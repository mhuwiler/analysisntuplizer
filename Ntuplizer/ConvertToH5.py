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
#print(frame)
variables = ["PT_Vector", "Eta_Vector", "Phi_Vector", "Charge", "DOCA" , "DOCA2D", "DOCAE", "DOCA2DE", "DZ", "NearDZ", "PvAssoQuality"]

dictionary = { 0: ["Eta_Vector", "eta"], 1 : ["Phi_Vector", "phi"], 2 : ["PT_Vector", "pt"], 3 : ["Charge", "charge"], 4 : ["PvAssoQuality", "PvAssoQuality"], 5 : ["DOCA", "doca"], 6 : ["DOCA2D", "doca2d"], 7 : ["DOCAE", "docae"], 8 :  ["DOCA2DE", "doca2de"], 9 : ["DZ", "dz"], 11 : ["NearDZ", "neardz"]}

data = frame.AsNumpy(variables)
print(data)




numevents =tree.GetEntries() if (options.maxentries < 0) else  min(options.maxentries, tree.GetEntries())
numpoints = options.numpoints
numvariables = options.numvariables

candlesize = 1
tracksize = numpoints-candlesize

# Creating the new datasets 
data_tracks = np.zeros((numevents, tracksize, numvariables))
data_muon = np.zeros((numevents, candlesize, numvariables))
label = np.zeros((numevents, tracksize))
label_muon = 2*np.ones((numevents, candlesize))


for i in range(numEvents):
  for key in dictionary:
    print("!!! key", key)
    print("!!! Dictionary[key][0]", dictionary[key][0])
    print("!!! Dictionary[key][1]", dictionary[key][1])
    print("!!! Data trackpt i = ", np.asarray(data[dictionary[key][0]][i])[:10])
    key_array = np.asarray(data[dictionary[key][0]][i])
    print("!!! key array = ", key_array.shape)
    print("!!! tracksize = ", tracksize)
    size = min(key_array.size, tracksize)
    if (dictionary[key][1] == 'pt'):
      data_tracks[i, 0:size, 2] = np.log(np.asarray(key_array, "f"))[0:size]
    else:
      data_tracks[i, 0:size, key ] = np.asarray(key_array, "f")[0:size]
      
    print ("finished ordering constituents")

  if (i%100 == 0): print ("Processing entry {}".format(i))

  #sizecandle = min(candlePt.size(), tracksize)

  #label[i, 0:size] = np.asarray(trackGenmatched, "f")[0:size]
'''
  data_muon[i, 0:sizecandle, 2] = np.log(np.asarray(candlePt, "f"))[0:sizecandle]
  data_muon[i, 0:sizecandle, 0] = np.asarray(candleEta, "f")[0:sizecandle]
  data_muon[i, 0:sizecandle, 1] = np.asarray(candlePhi, "f")[0:sizecandle]
  data_muon[i, 0:sizecandle, 3] = np.asarray(candleCharge, "f")[0:sizecandle]
  data_muon[i, 0:sizecandle, 12] = 1


trackPt= ROOT.vector("float")() #array.array('f', [0])
trackEta = ROOT.vector("float")() #array.array('f', [0])
trackPhi = ROOT.vector("float")() #array.array('f', [0])
trackCharge = ROOT.vector("float")() #array.array('f', [0])
trackDOCA2D = ROOT.vector("float")() #array.array('f', [0])
trackDOCA2DError = ROOT.vector("float")() #array.array('f', [0])
trackDOCA3D = ROOT.vector("float")() #array.array('f', [0])
trackDOCA3DError = ROOT.vector("float")() #array.array('f', [0])
trackDzToPV = ROOT.vector("float")() #array.array('f', [0])
trackDzToClosest = ROOT.vector("float")() #array.array('f', [0])
trackIsAssociatedPV = ROOT.vector("int")() #array.array('i', [0])
trackPVassociationQuality = ROOT.vector("float")() #array.array('f', [0])
trackGenmatched = ROOT.vector("int")() #array.array('i', [0])
candlePt = ROOT.vector("float")()
candleEta = ROOT.vector("float")()
candlePhi = ROOT.vector("float")()
candleCharge = ROOT.vector("float")()

tree.SetBranchStatus("*", 0)
tree.SetBranchStatus("BsDstarTauNu_Ds_pt", 1)
tree.SetBranchStatus("BsDstarTauNu_Ds_eta", 1)
tree.SetBranchStatus("BsDstarTauNu_Ds_phi", 1)
tree.SetBranchStatus("BsDstarTauNu_spi_charge", 1)
tree.SetBranchStatus("track_pt", 1)
tree.SetBranchStatus("track_eta", 1)
tree.SetBranchStatus("track_phi", 1)
tree.SetBranchStatus("track_charge", 1)
tree.SetBranchStatus("track_doca2D", 1)
tree.SetBranchStatus("track_doca2Derror", 1)
tree.SetBranchStatus("track_doca", 1)
tree.SetBranchStatus("track_docaerror", 1)
tree.SetBranchStatus("track_dzToPV", 1)
tree.SetBranchStatus("track_dzToClosestVertex", 1)
tree.SetBranchStatus("track_isAssociatedToPV", 1)
tree.SetBranchStatus("track_pvAssociationQuality", 1)
tree.SetBranchStatus("track_isgenmatched", 1)

tree.SetBranchAddress("BsDstarTauNu_Ds_pt", candlePt)
tree.SetBranchAddress("BsDstarTauNu_Ds_eta", candleEta)
tree.SetBranchAddress("BsDstarTauNu_Ds_phi", candlePhi)
tree.SetBranchAddress("BsDstarTauNu_spi_charge", candleCharge)
tree.SetBranchAddress("track_pt", trackPt)
tree.SetBranchAddress("track_eta", trackEta)
tree.SetBranchAddress("track_phi", trackPhi)
tree.SetBranchAddress("track_charge", trackCharge)
tree.SetBranchAddress("track_doca2D", trackDOCA2D)
tree.SetBranchAddress("track_doca2Derror", trackDOCA2DError)
tree.SetBranchAddress("track_doca", trackDOCA3D)
tree.SetBranchAddress("track_docaerror", trackDOCA3DError)
tree.SetBranchAddress("track_dzToPV", trackDzToPV)
tree.SetBranchAddress("track_dzToClosestVertex", trackDzToClosest)
tree.SetBranchAddress("track_isAssociatedToPV", trackIsAssociatedPV)
tree.SetBranchAddress("track_pvAssociationQuality", trackPVassociationQuality)
tree.SetBranchAddress("track_isgenmatched", trackGenmatched)
'''

#print tree.GetEntries()




finaldata = np.concatenate((data_muon,data_tracks),axis=1).tolist()
finallabel = np.concatenate((label_muon,label),axis=1).tolist()
print (finallabel)

if np.any(np.isnan(finaldata)): 
	print ("Warning! data contains NaN.")
	finaldata = np.nan_to_num(finaldata)



# Now wwrite it to an h5 file 
with h5py.File(options.outfile, "w") as f: 
	f.create_dataset('data', data=finaldata)
	f.create_dataset('label', data=finallabel)


#reduceddata = dict((k,data[k]) for k in variables if k in data)

#print reduceddata







