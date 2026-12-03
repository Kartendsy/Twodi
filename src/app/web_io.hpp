// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once

#ifdef __EMSCRIPTEN__

#include <emscripten/emscripten.h>

#include <string>



inline void webDownloadFile(const std::string &vfsPath,

                            const std::string &downloadName) {

  EM_ASM(

      {

        const path = UTF8ToString($0);

        const filename = UTF8ToString($1);

        const data = FS.readFile(path);

        const blob = new Blob([data], {

          type:

            "application/octet-stream"

        });

        const url = URL.createObjectURL(blob);

        const a = document.createElement("a");

        a.href = url;

        a.download = filename;

        document.body.appendChild(a);

        a.click();

        document.body.removeChild(a);

        URL.revokeObjectURL(url);

      },

      vfsPath.c_str(), downloadName.c_str());

}

#endif
