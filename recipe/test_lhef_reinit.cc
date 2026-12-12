// Regression test: initialise twice from a Les Houches Event File with a
// UserHooks object set, then generate events.
#include "Pythia8/Pythia.h"
using namespace Pythia8;
// UserHooks has a protected constructor.
class NoOpHooks : public UserHooks {};
int main() {
  Pythia pythia;
  pythia.readString("Beams:frameType = 4");
  pythia.readString("Beams:LHEF = ttbar.lhe");
  pythia.readString("Print:quiet = on");
  pythia.setUserHooksPtr(make_shared<NoOpHooks>());
  for (int iInit = 0; iInit < 2; ++iInit)
    if (!pythia.init()) return 1;
  // The dangling pointer is used on the first event after the second init().
  const int nEvent = 3;
  int nAccepted = 0;
  for (int iEvent = 0; iEvent < nEvent; ++iEvent)
    if (pythia.next()) ++nAccepted;
  cout << "accepted " << nAccepted << " of " << nEvent << " events" << endl;
  return nAccepted > 0 ? 0 : 1;
}
