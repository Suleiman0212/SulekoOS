#include "gop.h"
#include "utils.h"

GOPInfo gop_get() {
  print(L"Locating GOP...");
  EFI_GUID gop_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;

  EFI_STATUS status = gBS->LocateProtocol(&gop_guid, NULL, (void **)&gop);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to get GOP");
    end_error();
    return (GOPInfo){NULL, 0, 0, 0};
  }

  print_done();
  return (GOPInfo){(UINT32 *)gop->Mode->FrameBufferBase,
                   gop->Mode->Info->HorizontalResolution,
                   gop->Mode->Info->VerticalResolution,
                   gop->Mode->Info->PixelsPerScanLine};
}
