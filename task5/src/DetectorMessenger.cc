// $Id: DetectorMessenger.cc 94 2010-01-26 13:18:30Z adotti $
/**
 * @file
 * @brief Implements class DetectorMessenger.
 */

#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithoutParameter.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction * det)
  : detector(det)
  , detDir(0)
{ 
      detDir = new G4UIdirectory("/det/");
      detDir->SetGuidance("detector construction commands");
    
      updateCmd = new G4UIcmdWithoutParameter("/det/update",this);
      updateCmd->SetGuidance("force to recompute geometry.");
      updateCmd->SetGuidance("This command MUST be applied before \"beamOn\" ");
      updateCmd->SetGuidance("if you changed geometrical value(s).");
      updateCmd->AvailableForStates(G4State_Idle);

}

DetectorMessenger::~DetectorMessenger()
{
       delete updateCmd;
     
       delete detDir;  
}

     void DetectorMessenger::SetNewValue(G4UIcommand* command,G4String newValue)
     {
       if ( command == updateCmd )
         detector->UpdateGeometry();
     }
