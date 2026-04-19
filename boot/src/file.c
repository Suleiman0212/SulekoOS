#include "file.h"
#include "utils.h"

File file_load(EFI_HANDLE image, CHAR16 *path) {
  print(L"Loading ");
  print(path);
  print(L"...");
  // Get volume
  EFI_LOADED_IMAGE *loaded_image = NULL;
  EFI_GUID lip_guid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
  EFI_FILE_IO_INTERFACE *io_volume;
  EFI_GUID fs_guid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
  EFI_FILE_HANDLE volume;

  gBS->HandleProtocol(image, &lip_guid, (void **)&loaded_image);
  gBS->HandleProtocol(loaded_image->DeviceHandle, &fs_guid, (VOID *)&io_volume);
  io_volume->OpenVolume(io_volume, &volume);

  // Open
  EFI_FILE_HANDLE file_handle;
  EFI_STATUS status =
      volume->Open(volume, &file_handle, path, EFI_FILE_MODE_READ,
                   EFI_FILE_READ_ONLY | EFI_FILE_HIDDEN | EFI_FILE_SYSTEM);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to open file");
    end_error();
    return (File){NULL, 0};
  }

  // Size
  UINTN info_size = sizeof(EFI_FILE_INFO) + 256;
  EFI_FILE_INFO *file_info;
  gBS->AllocatePool(EfiLoaderData, info_size, (void **)&file_info);
  EFI_GUID info_guid = EFI_FILE_INFO_ID;
  file_handle->GetInfo(file_handle, &info_guid, &info_size, file_info);
  UINTN file_size = file_info->FileSize;
  gBS->FreePool(file_info);

  UINT8 *buffer;
  status = gBS->AllocatePool(EfiLoaderData, file_size, (void **)&buffer);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to allocate buffer");
    end_error();
    return (File){NULL, 0};
  }
  status = file_handle->Read(file_handle, &file_size, buffer);
  if (EFI_ERROR(status)) {
    start_error();
    print(L"failed to read file");
    end_error();
    return (File){NULL, 0};
  }

  file_handle->Close(file_handle);
  volume->Close(volume);

  print_done();
  return (File){buffer, file_size};
}
