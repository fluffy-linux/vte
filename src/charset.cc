/*
 * Copyright © 2019 Christian Persch
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "config.h"

#include "charset.hh"

#include <dlfcn.h>

#include <mutex>

namespace vte::base {

/* An ELF note names the library, so that what packages vte can tell without
 * running it: see
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/.
 */
#ifdef __ELF__
#define DLOPEN_NOTE \
        "[{\"feature\":\"icu\",\"description\":\"Encodings other than UTF-8\"," \
        "\"priority\":\"recommended\",\"soname\":[\"" VTE_CHARSET_MODULE "\"]}]"

[[gnu::used, gnu::section(".note.dlopen"), gnu::aligned(4)]]
static struct {
        uint32_t namesz, descsz, type;
        char name[4];
        char desc[(sizeof DLOPEN_NOTE + 3) / 4 * 4];
} const dlopen_note = { 4, sizeof DLOPEN_NOTE, 0x407c0c0a, "FDO", DLOPEN_NOTE };
#endif

CharsetModule const*
charset_module(GError** error)
{
        static std::once_flag once;
        static CharsetModule const* module = nullptr;
        static std::string why;

        std::call_once(once, [] {
                auto const library = dlopen(VTE_CHARSET_MODULE, RTLD_NOW | RTLD_LOCAL);
                if (library)
                        module = reinterpret_cast<CharsetModule const*>(dlsym(library, VTE_CHARSET_MODULE_SYMBOL));
                if (!module)
                        why = dlerror();
        });

        if (!module)
                g_set_error(error, G_CONVERT_ERROR, G_CONVERT_ERROR_NO_CONVERSION,
                            "Only UTF-8 is supported: %s", why.c_str());

        return module;
}

} // namespace vte::base
