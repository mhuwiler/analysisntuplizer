#!/usr/bin/env python


from __future__ import division, print_function

import os
import sys
import time
from datetime import datetime
from argparse import ArgumentParser
from xml.dom.minidom import parse


def stripLine(line, pattern): 
	line = line.replace(pattern, "")
	t = time.strptime(line, "%H:%M:%S")
	dt = datetime.fromtimestamp(time.mktime(t))
	timevalue = dt.hour + dt.minute/60.
	return timevalue



def PromptYesNo(answerasbool=False): 
	# Inspired from Fabrice Couderc 
	rep = ''
	while not rep in [ 'yes', 'no' ]:
		rep = raw_input( "(type 'yes' or 'no'): " ).lower()
	if (answerasbool): 
		if (rep == 'yes'): 
			return True
		else: 
			return False
	return rep

def HoldUntilKeyPress(otherThanEnter=False): 
	# Inspired from Fabrice Couderc 
	rep = ''
	if otherThanEnter: 
		while rep in [ "" ]:
			rep = raw_input( "Press a key to continue... " ).lower()
	else:
		rep = raw_input( "Press a key to continue... " ).lower()
	
	return

if __name__ == "__main__":

	parser = ArgumentParser(description="CheckFiles")
	parser.add_argument("--debug", dest="debug", action="store_true", default=False, help="Turn on debug output")
	parser.add_argument("--name", dest="name", action="store", type=str, default="Default", help="Production name")
	parser.add_argument("--sample", dest="sample", action="store", type=str, default="Sig", help="Which sample to submit")
	parser.add_argument("--match", dest="match", action="store_true", default=False, help="Do gen matching")

	defaultvalues = {"f": "-999.", "i": "-999", "b": "false", "d": "-999.", "s": "\"\"" } # since code generation given as string

	candidates = {"tau" : True, "B" : True, "D0" : False, "Dstar" : False}

	
	options = parser.parse_args()

	with open("Variables.xml") as variables: 
		document = parse(variables)

		print(document.encoding)

		for candidate, both in candidates.items(): 
			element = document.getElementById(candidate)

			with open(os.path.expandvars("$CMSSW_BASE/src/EXOVVNtuplizerRunII/Ntuplizer/interface/{}objectcontent.gcf".format(candidate)), "w") as objectfile: 
				with open("./interface/{}variables.gcf".format(candidate), "w") as branchinclude: 
					with open("./plugins/{}branches.gcf".format(candidate), "w") as bracnhassignement: 
						with open("./plugins/{}branchcleaning.gcf".format(candidate), "w") as branchcleaning: 
							with open("./plugins/{}filling.gcf".format(candidate), "w") as filling: 
								with open("./plugins/{}vfilling.gcf".format(candidate), "w") as vfilling: 

									objectvars = element.getElementsByTagName("Variable")
									lines = []
									for var in objectvars: 
										if (options.debug): print("Attributes: name={} type={}".format(var.getAttribute("name"), var.getAttribute("type")))
										name = var.getAttribute("name")
										assert(name), "Variable has no field \"name\""
										vartype = var.getAttribute("type")
										assert(vartype), "Variable {} no field \"type\"".format(name)
										vartype = vartype.lower()
										assert(vartype in defaultvalues), "Variable {} has unsupported type: {}".format(name)
										branch = var.getAttribute("branch")
										if (not branch): 
											branch = "{}_{}".format(candidate, name)
											if (options.debug): print("Using variable name as branch name: {}".format(branch))
										vbranch = var.getAttribute("vbranch")
										if (not vbranch): 
											vbranch = "v_"+branch
											if (options.debug): print("Using variable default name as vbranch name: {}".format(vbranch))
										if (both): 
											branch = "pttau_"+branch # Adding a prefix to the max tau pt branches
										default = var.getAttribute("default")
										if (not default): 
											default = defaultvalues[vartype]
											if (options.debug): print("Using variable default name as default name: {}".format(default))

										# Start writing out the generated code
										cpptype = ""
										branchtypesuffix = ""
										branchtype = ""
										if (vartype == "f"): 
											cpptype = "float"
											branchtypesuffix = "/F"
										elif (vartype == "i"): 
											cpptype = "int"
											branchtypesuffix = "/I"
										elif (vartype == "b"): 
											cpptype = "bool"
											branchtypesuffix = "/I" # Use here O for bool branches (if int branch OK, implicit conversion: https://stackoverflow.com/questions/5369770/bool-to-int-conversion)
											branchtype = "int"
										elif (vartype == "d"):
											cpptype = "double"
											branchtypesuffix = "/F" # If really want to store double put D here 
											branchtype = "float"
										elif (vartype == "s"):
											cpptype = "std::string"
											branchtypesuffix = "" 
										else: 
											raise AttributeError, "No known type: {}".format(vartype)
										assert(cpptype)
										#assert(branchtypesuffix)

										objectfile.write("{} {} = {};\n".format(cpptype, name, default))

										if (branchtype == ""): 
											filling.write("branches.{} = obj.{};\n".format(branch, name))
											if (both): 
												vfilling.write("branches.{}.push_back(obj.{});\n".format(vbranch, name))
											branchtype = cpptype
										else:
											filling.write("branches.{} = static_cast<{}>(obj.{});\n".format(branch, branchtype, name))
											if (both): 
												vfilling.write("branches.{}.push_back(static_cast<{}>(obj.{}));\n".format(vbranch, branchtype, name))

										branchinclude.write("{} {};\n".format(branchtype, branch))
										if (both): branchinclude.write("std::vector<{}> {};\n".format(branchtype, vbranch))

										if (branchtypesuffix): 
											lines.append("tree_->Branch(\"{}\", &{}, \"{}\");\n".format(branch, branch, branch+branchtypesuffix))
										else:
											lines.append("tree_->Branch(\"{}\", &{});\n".format(branch, branch))
										if (both): 
											bracnhassignement.write("tree_->Branch(\"{}\", &{});\n".format(vbranch, vbranch))

										if (both): 
											branchcleaning.write("{}.clear();\n".format(vbranch))
										branchcleaning.write("{} = {};\n".format(branch, default)) # Some variables need to be reset

									for line in lines: 
										bracnhassignement.write(line)


	print("\nSucessfully generated object variables!\n\n")

		


		


