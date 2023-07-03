import ROOT
#from ROOT.TColor import CreateColorWheel
#from ROOT.TColor import h
import sys
import numpy as np

if len( sys.argv ) != 3:
  print " USAGE : %s <input file > <output file >"%( sys . argv [0])
  sys.exit (1)

inFileName = sys . argv [1]
outFileName = sys . argv [2]
print (" Reading from ", inFileName , "and writing to", outFileName)

dictionary = {0: ["eta", -2.8, 2.8, "Eta_Vector"], 1: ["phi", -3., 3., "Phi_Vector"], 2: ["pt", -1., 18., "PT_Vector"], 3: ["charge", -1.1, 1.1, "Charge"] , 4: ["pvAssociationQuality", -1, 7, "PvAssoQuality"], 5: ["doca3d", -1, 1, "DOCA"], 6: ["doca2d", -1, 1, "DOCA2D"], 7: ["doca3de", 0., 0.09, "DOCAE"], 8: ["doca2de", 0., 0.2, "DOCA2DE"], 9: ["dz", -0.2, 1.5, "DZ"], 10: ["nearDz", -0.1, 0.1, "NearDZ"]}

inFile = ROOT . TFile . Open ( inFileName ," READ ")
tree = inFile . Get ("ntuplizer/tree")

canvas = ROOT . TCanvas ("canvas")
canvas . cd ()
canvas . Print ( "ROOT_Test_figures/root_histo_medium_bgen.pdf[")

for key in dictionary:
  name = dictionary[key][0]
  lower = dictionary[key][1]
  upper = dictionary[key][2]
  variable = dictionary[key][3]
  print(name, lower, upper)
  mll = ROOT . TH1D (name ,name ,75 ,lower ,upper)
  
  for entryNum in range (0 , tree . GetEntries ()):
    tree . GetEntry ( entryNum )
    entry = getattr ( tree , variable)
    for j in entry:
      mll . Fill (j)
      if np.isnan(j):
        print("!!! Sheep")
       
  mll . SetDirectory (0)
  mll.Draw("h")
  canvas.Print("ROOT_Test_figures/root_histo_medium_bgen.pdf") 
  

canvas . Print ( "ROOT_Test_figures/root_histo_medium_bgen.pdf]")
inFile . Close ()
outHistFile = ROOT.TFile.Open (outFileName ,"RECREATE")
outHistFile . cd ()
mll . Write ()
outHistFile . Close ()



print ("this is my script")