/* Copyright 2026 Google LLC
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at
      http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

/* Exercises the .cube LUT parser reached through
 * cmsCreateDeviceLinkFromCubeFile(). The .cube grammar is handled by a
 * separate keyword table (TabKeysCUBE) and a separate top-level parser
 * (ParseCube) inside cmscgats.c, so it is not reached by cmsIT8_load_fuzzer
 * or by any of the ICC profile targets.
 *
 * The API only accepts a path, so the input is materialised on disk first,
 * following the same pattern as cms_profile_fuzzer.c.
 */

#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

#include "lcms2.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  if (size == 0)
    return 0;

  char filename[256];
  sprintf(filename, "/tmp/libfuzzer.%d.cube", getpid());
  FILE *fp = fopen(filename, "wb");
  if (!fp) {
    return 0;
  }
  fwrite(data, size, 1, fp);
  fclose(fp);

  cmsHPROFILE hProfile = cmsCreateDeviceLinkFromCubeFile(filename);
  if (hProfile) {
    cmsCloseProfile(hProfile);
  }

  unlink(filename);
  return 0;
}
