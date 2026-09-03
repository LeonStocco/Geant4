#include "StackingAction.hh"
#include "G4ClassificationOfNewTrack.hh"
#include "G4Track.hh"
#include "Analysis.hh"
#include "G4Gamma.hh"
#include "G4Neutron.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"


StackingAction::StackingAction()
{
}


StackingAction::~StackingAction() {
}


G4ClassificationOfNewTrack 
StackingAction::ClassifyNewTrack( const G4Track * aTrack ) {

  G4ClassificationOfNewTrack result( fUrgent );
  Analysis* analysis = Analysis::GetInstance();
  if ( aTrack->GetParentID() > 0 )//This is a secondary
  {
		analysis->AddSecondary(1);
  }

  //This method returns the definition of the partycle type
  G4ParticleDefinition * particleType = aTrack->GetDefinition();

  //Count particles above threshold.
  G4double thresh = 30*MeV;

  //-------------
  // Exercise 4b 1
  //-------------
  //You can find what particle is the track comparing its particleType variable with the
  //static definition of Gamma, Nuetron etc:
  if ( particleType == G4Gamma::GammaDefinition() )
  {
    // Check that the particle is a Gamma and that its kinetic energy is above threshold:
    // to get track kinetic energy use:
    if ( aTrack->GetKineticEnergy() > thresh )
    {
      // To increase the counter for gammas of 1 use:
      analysis->AddGammas(1);
    }
  }

  // do the same for Neutrons using:
  if ( particleType == G4Neutron::NeutronDefinition() )
  {
    // Check that the particle is a Neutron and that its kinetic energy is above threshold:
    // to get track kinetic energy use:
    if ( aTrack->GetKineticEnergy() > thresh )
    {
      // To increase the counter for neutrons of 1 use:
      analysis->AddNeutrons(1);
    }
  }

  //--------------
  // Exercise 4b 2
  //--------------
  // To kill a track you need to change the value of result
  // to status fKill:
  // Check if the particle is a gamma and in case kill it.
  if (particleType == G4Gamma::GammaDefinition())
  {
      result = fKill;
  }
  return result;

}

