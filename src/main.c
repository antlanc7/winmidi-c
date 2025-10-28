#include <Windows.h>
#include <mmsystem.h>
#include <stdbool.h>
#include <stdio.h>

#define FROM_CB "event: "

void CALLBACK MidiInProc(HMIDIIN hMidiIn, UINT wMsg, DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
  UINT midiInDeviceId;
  MMRESULT res = midiInGetID(hMidiIn, &midiInDeviceId);
  if (res != MMSYSERR_NOERROR) {
    perror("midiInGetID failed: invalid midiIn handle");
  }
  switch (wMsg) {
    case MM_MIM_OPEN:
      printf(FROM_CB "MIDI input ID %u opened\n", midiInDeviceId);
      break;
    case MM_MIM_CLOSE:
      printf(FROM_CB "MIDI input ID %u closed\n", midiInDeviceId);
      break;
    case MM_MIM_DATA:
      printf(FROM_CB "MIDI input ID %u data: ", midiInDeviceId);
      {
        BYTE* data = (BYTE*)&dwParam1;
        for (UINT i = 0; i < 3; i++) {
          printf("%02X ", data[i]);
        }
        printf("\n");
      }
      break;
    default:
      break;
  }
}

int main() {
  UINT nDevices = midiInGetNumDevs();
  printf("Found %d devices\n", nDevices);
  for (UINT i = 0; i < nDevices; i++) {
    MIDIINCAPS midiInCaps;
    MMRESULT res = midiInGetDevCaps(i, &midiInCaps, sizeof(midiInCaps));
    if (res == MMSYSERR_NOERROR) {
      printf("Device %d: %s\n", i, midiInCaps.szPname);
    }
  }
  if (nDevices == 0) {
    printf("No MIDI input devices found. Exiting.\n");
    return 1;
  }
  UINT deviceIndex = 0;
  printf("\nSelect MIDI device (0-%u): ", nDevices - 1);
  if (scanf("%u", &deviceIndex) != 1 || deviceIndex >= nDevices) {
    printf("Invalid device index.\n");
    return 1;
  }

  HMIDIIN midiIn;
  MMRESULT res = midiInOpen(&midiIn, deviceIndex, (DWORD_PTR)MidiInProc, (DWORD_PTR)NULL, CALLBACK_FUNCTION);
  if (res == MMSYSERR_NOERROR) {
    printf("MIDI input device with id %u opened\n", deviceIndex);
  }

  midiInStart(midiIn);

  while (true) {
    if (_kbhit()) {
      int ch = _getch();
      if (ch == VK_ESCAPE || ch == 'q' || ch == 'Q') {  // 27 = ESC key
        break;
      }
    }

    Sleep(100);  // Keep loop lightweight
  }

  midiInStop(midiIn);
  midiInClose(midiIn);
  printf("MIDI input closed, exiting...\n");
  return 0;
}