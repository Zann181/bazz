/* ------------------------------------------------------------
author: "Motaz + Codex"
name: "bazz- v1"
version: "1.0"
Code generated with Faust 2.54.9 (https://faust.grame.fr)
Compilation options: -a /usr/share/faust/bench.cpp -lang cpp -i -es 1 -mcd 16 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __mydsp_H__
#define  __mydsp_H__

/************************************************************************
 IMPORTANT NOTE : this file contains two clearly delimited sections :
 the ARCHITECTURE section (in two parts) and the USER section. Each section
 is governed by its own copyright and license. Please check individually
 each section for license and copyright information.
 *************************************************************************/

/******************* BEGIN bench.cpp ****************/

/************************************************************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This Architecture section is free software; you can redistribute it
 and/or modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 3 of
 the License, or (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.
 
 You should have received a copy of the GNU General Public License
 along with this program; If not, see <http://www.gnu.org/licenses/>.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 
 ************************************************************************
 ************************************************************************/

#include <iostream>

/************************** BEGIN dsp-bench.h ***************************
FAUST Architecture File
Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
---------------------------------------------------------------------
This program is free software; you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published by
the Free Software Foundation; either version 2.1 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.

EXCEPTION : As a special exception, you may create a larger work
that contains this FAUST architecture section and distribute
that work under terms of your choice, so long as this FAUST
architecture section is not modified.
************************************************************************/

#ifndef __dsp_bench__
#define __dsp_bench__

#include <cmath>
#include <limits.h>
#include <sys/time.h>
#include <stdio.h>
#include <fstream>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>
#include <pwd.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

/************************** BEGIN dsp.h ********************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ************************************************************************/

#ifndef __dsp__
#define __dsp__

#include <string>
#include <vector>

/************************************************************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ***************************************************************************/

#ifndef __export__
#define __export__

#define FAUSTVERSION "2.54.9"

// Use FAUST_API for code that is part of the external API but is also compiled in faust and libfaust
// Use LIBFAUST_API for code that is compiled in faust and libfaust

#ifdef _WIN32
    #pragma warning (disable: 4251)
    #ifdef FAUST_EXE
        #define FAUST_API
        #define LIBFAUST_API
    #elif FAUST_LIB
        #define FAUST_API __declspec(dllexport)
        #define LIBFAUST_API __declspec(dllexport)
    #else
        #define FAUST_API
        #define LIBFAUST_API 
    #endif
#else
    #ifdef FAUST_EXE
        #define FAUST_API
        #define LIBFAUST_API
    #else
        #define FAUST_API __attribute__((visibility("default")))
        #define LIBFAUST_API __attribute__((visibility("default")))
    #endif
#endif

#endif

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

struct FAUST_API UI;
struct FAUST_API Meta;

/**
 * DSP memory manager.
 */

struct FAUST_API dsp_memory_manager {
    
    virtual ~dsp_memory_manager() {}
    
    /**
     * Inform the Memory Manager with the number of expected memory zones.
     * @param count - the number of expected memory zones
     */
    virtual void begin(size_t /*count*/) {}
    
    /**
     * Give the Memory Manager information on a given memory zone.
     * @param size - the size in bytes of the memory zone
     * @param reads - the number of Read access to the zone used to compute one frame
     * @param writes - the number of Write access to the zone used to compute one frame
     */
    virtual void info(size_t /*size*/, size_t /*reads*/, size_t /*writes*/) {}

    /**
     * Inform the Memory Manager that all memory zones have been described,
     * to possibly start a 'compute the best allocation strategy' step.
     */
    virtual void end() {}
    
    /**
     * Allocate a memory zone.
     * @param size - the memory zone size in bytes
     */
    virtual void* allocate(size_t size) = 0;
    
    /**
     * Destroy a memory zone.
     * @param ptr - the memory zone pointer to be deallocated
     */
    virtual void destroy(void* ptr) = 0;
    
};

/**
* Signal processor definition.
*/

class FAUST_API dsp {

    public:

        dsp() {}
        virtual ~dsp() {}

        /* Return instance number of audio inputs */
        virtual int getNumInputs() = 0;
    
        /* Return instance number of audio outputs */
        virtual int getNumOutputs() = 0;
    
        /**
         * Trigger the ui_interface parameter with instance specific calls
         * to 'openTabBox', 'addButton', 'addVerticalSlider'... in order to build the UI.
         *
         * @param ui_interface - the user interface builder
         */
        virtual void buildUserInterface(UI* ui_interface) = 0;
    
        /* Return the sample rate currently used by the instance */
        virtual int getSampleRate() = 0;
    
        /**
         * Global init, calls the following methods:
         * - static class 'classInit': static tables initialization
         * - 'instanceInit': constants and instance state initialization
         *
         * @param sample_rate - the sampling rate in Hz
         */
        virtual void init(int sample_rate) = 0;

        /**
         * Init instance state
         *
         * @param sample_rate - the sampling rate in Hz
         */
        virtual void instanceInit(int sample_rate) = 0;
    
        /**
         * Init instance constant state
         *
         * @param sample_rate - the sampling rate in Hz
         */
        virtual void instanceConstants(int sample_rate) = 0;
    
        /* Init default control parameters values */
        virtual void instanceResetUserInterface() = 0;
    
        /* Init instance state (like delay lines...) but keep the control parameter values */
        virtual void instanceClear() = 0;
 
        /**
         * Return a clone of the instance.
         *
         * @return a copy of the instance on success, otherwise a null pointer.
         */
        virtual dsp* clone() = 0;
    
        /**
         * Trigger the Meta* parameter with instance specific calls to 'declare' (key, value) metadata.
         *
         * @param m - the Meta* meta user
         */
        virtual void metadata(Meta* m) = 0;
    
        /**
         * DSP instance computation, to be called with successive in/out audio buffers.
         *
         * @param count - the number of frames to compute
         * @param inputs - the input audio buffers as an array of non-interleaved FAUSTFLOAT samples (eiher float, double or quad)
         * @param outputs - the output audio buffers as an array of non-interleaved FAUSTFLOAT samples (eiher float, double or quad)
         *
         */
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) = 0;
    
        /**
         * DSP instance computation: alternative method to be used by subclasses.
         *
         * @param date_usec - the timestamp in microsec given by audio driver.
         * @param count - the number of frames to compute
         * @param inputs - the input audio buffers as an array of non-interleaved FAUSTFLOAT samples (either float, double or quad)
         * @param outputs - the output audio buffers as an array of non-interleaved FAUSTFLOAT samples (either float, double or quad)
         *
         */
        virtual void compute(double /*date_usec*/, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) { compute(count, inputs, outputs); }
       
};

/**
 * Generic DSP decorator.
 */

class FAUST_API decorator_dsp : public dsp {

    protected:

        dsp* fDSP;

    public:

        decorator_dsp(dsp* dsp = nullptr):fDSP(dsp) {}
        virtual ~decorator_dsp() { delete fDSP; }

        virtual int getNumInputs() { return fDSP->getNumInputs(); }
        virtual int getNumOutputs() { return fDSP->getNumOutputs(); }
        virtual void buildUserInterface(UI* ui_interface) { fDSP->buildUserInterface(ui_interface); }
        virtual int getSampleRate() { return fDSP->getSampleRate(); }
        virtual void init(int sample_rate) { fDSP->init(sample_rate); }
        virtual void instanceInit(int sample_rate) { fDSP->instanceInit(sample_rate); }
        virtual void instanceConstants(int sample_rate) { fDSP->instanceConstants(sample_rate); }
        virtual void instanceResetUserInterface() { fDSP->instanceResetUserInterface(); }
        virtual void instanceClear() { fDSP->instanceClear(); }
        virtual decorator_dsp* clone() { return new decorator_dsp(fDSP->clone()); }
        virtual void metadata(Meta* m) { fDSP->metadata(m); }
        // Beware: subclasses usually have to overload the two 'compute' methods
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) { fDSP->compute(count, inputs, outputs); }
        virtual void compute(double date_usec, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) { fDSP->compute(date_usec, count, inputs, outputs); }
    
};

/**
 * DSP factory class, used with LLVM and Interpreter backends
 * to create DSP instances from a compiled DSP program.
 */

class FAUST_API dsp_factory {
    
    protected:
    
        // So that to force sub-classes to use deleteDSPFactory(dsp_factory* factory);
        virtual ~dsp_factory() {}
    
    public:
    
        virtual std::string getName() = 0;
        virtual std::string getSHAKey() = 0;
        virtual std::string getDSPCode() = 0;
        virtual std::string getCompileOptions() = 0;
        virtual std::vector<std::string> getLibraryList() = 0;
        virtual std::vector<std::string> getIncludePathnames() = 0;
        virtual std::vector<std::string> getWarningMessages() = 0;
    
        virtual dsp* createDSPInstance() = 0;
    
        virtual void setMemoryManager(dsp_memory_manager* manager) = 0;
        virtual dsp_memory_manager* getMemoryManager() = 0;
    
};

// Denormal handling

#if defined (__SSE__)
#include <xmmintrin.h>
#endif

class FAUST_API ScopedNoDenormals {
    
    private:
    
        intptr_t fpsr = 0;
        
        void setFpStatusRegister(intptr_t fpsr_aux) noexcept
        {
        #if defined (__arm64__) || defined (__aarch64__)
            asm volatile("msr fpcr, %0" : : "ri" (fpsr_aux));
        #elif defined (__SSE__)
            // The volatile keyword here is needed to workaround a bug in AppleClang 13.0
            // which aggressively optimises away the variable otherwise
            volatile uint32_t fpsr_w = static_cast<uint32_t>(fpsr_aux);
            _mm_setcsr(fpsr_w);
        #endif
        }
        
        void getFpStatusRegister() noexcept
        {
        #if defined (__arm64__) || defined (__aarch64__)
            asm volatile("mrs %0, fpcr" : "=r" (fpsr));
        #elif defined (__SSE__)
            fpsr = static_cast<intptr_t>(_mm_getcsr());
        #endif
        }
    
    public:
    
        ScopedNoDenormals() noexcept
        {
        #if defined (__arm64__) || defined (__aarch64__)
            intptr_t mask = (1 << 24 /* FZ */);
        #elif defined (__SSE__)
        #if defined (__SSE2__)
            intptr_t mask = 0x8040;
        #else
            intptr_t mask = 0x8000;
        #endif
        #else
            intptr_t mask = 0x0000;
        #endif
            getFpStatusRegister();
            setFpStatusRegister(fpsr | mask);
        }
        
        ~ScopedNoDenormals() noexcept
        {
            setFpStatusRegister(fpsr);
        }

};

#define AVOIDDENORMALS ScopedNoDenormals ftz_scope;

#endif

/************************** END dsp.h **************************/
/************************** BEGIN MapUI.h ******************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ***********************************************************************/

#ifndef FAUST_MAPUI_H
#define FAUST_MAPUI_H

#include <vector>
#include <map>
#include <string>
#include <stdio.h>

/************************** BEGIN UI.h *****************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ********************************************************************/

#ifndef __UI_H__
#define __UI_H__


#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

/*******************************************************************************
 * UI : Faust DSP User Interface
 * User Interface as expected by the buildUserInterface() method of a DSP.
 * This abstract class contains only the method that the Faust compiler can
 * generate to describe a DSP user interface.
 ******************************************************************************/

struct Soundfile;

template <typename REAL>
struct FAUST_API UIReal {
    
    UIReal() {}
    virtual ~UIReal() {}
    
    // -- widget's layouts
    
    virtual void openTabBox(const char* label) = 0;
    virtual void openHorizontalBox(const char* label) = 0;
    virtual void openVerticalBox(const char* label) = 0;
    virtual void closeBox() = 0;
    
    // -- active widgets
    
    virtual void addButton(const char* label, REAL* zone) = 0;
    virtual void addCheckButton(const char* label, REAL* zone) = 0;
    virtual void addVerticalSlider(const char* label, REAL* zone, REAL init, REAL min, REAL max, REAL step) = 0;
    virtual void addHorizontalSlider(const char* label, REAL* zone, REAL init, REAL min, REAL max, REAL step) = 0;
    virtual void addNumEntry(const char* label, REAL* zone, REAL init, REAL min, REAL max, REAL step) = 0;
    
    // -- passive widgets
    
    virtual void addHorizontalBargraph(const char* label, REAL* zone, REAL min, REAL max) = 0;
    virtual void addVerticalBargraph(const char* label, REAL* zone, REAL min, REAL max) = 0;
    
    // -- soundfiles
    
    virtual void addSoundfile(const char* label, const char* filename, Soundfile** sf_zone) = 0;
    
    // -- metadata declarations
    
    virtual void declare(REAL* /*zone*/, const char* /*key*/, const char* /*val*/) {}

    // To be used by LLVM client
    virtual int sizeOfFAUSTFLOAT() { return sizeof(FAUSTFLOAT); }
};

struct FAUST_API UI : public UIReal<FAUSTFLOAT> {
    UI() {}
    virtual ~UI() {}
};

#endif
/**************************  END  UI.h **************************/
/************************** BEGIN PathBuilder.h **************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ************************************************************************/

#ifndef __PathBuilder__
#define __PathBuilder__

#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <regex>


/*******************************************************************************
 * PathBuilder : Faust User Interface
 * Helper class to build complete hierarchical path for UI items.
 ******************************************************************************/

class FAUST_API PathBuilder {

    protected:
    
        std::vector<std::string> fControlsLevel;
        std::vector<std::string> fFullPaths;
        std::map<std::string, std::string> fFull2Short;  // filled by computeShortNames()
    
        /**
         * @brief check if a character is acceptable for an ID
         *
         * @param c
         * @return true is the character is acceptable for an ID
         */
        bool isIDChar(char c) const
        {
            return ((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')) || ((c >= '0') && (c <= '9'));
        }
    
        /**
         * @brief remove all "/0x00" parts
         *
         * @param src
         * @return modified string
         */
        std::string remove0x00(const std::string& src) const
        {
            return std::regex_replace(src, std::regex("/0x00"), "");
        }
    
        /**
         * @brief replace all non ID char with '_' (one '_' may replace several non ID char)
         *
         * @param src
         * @return modified string
         */
        std::string str2ID(const std::string& src) const
        {
            std::string dst;
            bool need_underscore = false;
            for (char c : src) {
                if (isIDChar(c) || (c == '/')) {
                    if (need_underscore) {
                        dst.push_back('_');
                        need_underscore = false;
                    }
                    dst.push_back(c);
                } else {
                    need_underscore = true;
                }
            }
            return dst;
        }
    
        /**
         * @brief Keep only the last n slash-parts
         *
         * @param src
         * @param n : 1 indicates the last slash-part
         * @return modified string
         */
        std::string cut(const std::string& src, int n) const
        {
            std::string rdst;
            for (int i = int(src.length())-1; i >= 0; i--) {
                char c = src[i];
                if (c != '/') {
                    rdst.push_back(c);
                } else if (n == 1) {
                    std::string dst;
                    for (int j = int(rdst.length())-1; j >= 0; j--) {
                        dst.push_back(rdst[j]);
                    }
                    return dst;
                } else {
                    n--;
                    rdst.push_back(c);
                }
            }
            return src;
        }
    
        void addFullPath(const std::string& label) { fFullPaths.push_back(buildPath(label)); }
    
        /**
         * @brief Compute the mapping between full path and short names
         */
        void computeShortNames()
        {
            std::vector<std::string>           uniquePaths;  // all full paths transformed but made unique with a prefix
            std::map<std::string, std::string> unique2full;  // all full paths transformed but made unique with a prefix
            char num_buffer[16];
            int pnum = 0;
        
            for (const auto& s : fFullPaths) {
                sprintf(num_buffer, "%d", pnum++);
                std::string u = "/P" + std::string(num_buffer) + str2ID(remove0x00(s));
                uniquePaths.push_back(u);
                unique2full[u] = s;  // remember the full path associated to a unique path
            }
        
            std::map<std::string, int> uniquePath2level;                // map path to level
            for (const auto& s : uniquePaths) uniquePath2level[s] = 1;   // we init all levels to 1
            bool have_collisions = true;
        
            while (have_collisions) {
                // compute collision list
                std::set<std::string>              collisionSet;
                std::map<std::string, std::string> short2full;
                have_collisions = false;
                for (const auto& it : uniquePath2level) {
                    std::string u = it.first;
                    int n = it.second;
                    std::string shortName = cut(u, n);
                    auto p = short2full.find(shortName);
                    if (p == short2full.end()) {
                        // no collision
                        short2full[shortName] = u;
                    } else {
                        // we have a collision, add the two paths to the collision set
                        have_collisions = true;
                        collisionSet.insert(u);
                        collisionSet.insert(p->second);
                    }
                }
                for (const auto& s : collisionSet) uniquePath2level[s]++;  // increase level of colliding path
            }
        
            for (const auto& it : uniquePath2level) {
                std::string u = it.first;
                int n = it.second;
                std::string shortName = replaceCharList(cut(u, n), {'/'}, '_');
                fFull2Short[unique2full[u]] = shortName;
            }
        }
    
        std::string replaceCharList(const std::string& str, const std::vector<char>& ch1, char ch2)
        {
            auto beg = ch1.begin();
            auto end = ch1.end();
            std::string res = str;
            for (size_t i = 0; i < str.length(); ++i) {
                if (std::find(beg, end, str[i]) != end) res[i] = ch2;
            }
            return res;
        }
     
    public:
    
        PathBuilder() {}
        virtual ~PathBuilder() {}
    
        // Return true for the first level of groups
        bool pushLabel(const std::string& label) { fControlsLevel.push_back(label); return fControlsLevel.size() == 1;}
    
        // Return true for the last level of groups
        bool popLabel() { fControlsLevel.pop_back(); return fControlsLevel.size() == 0; }
    
        std::string buildPath(const std::string& label)
        {
            std::string res = "/";
            for (size_t i = 0; i < fControlsLevel.size(); i++) {
                res = res + fControlsLevel[i] + "/";
            }
            res += label;
            return replaceCharList(res, {' ', '#', '*', ',', '?', '[', ']', '{', '}', '(', ')'}, '_');
        }
    
};

#endif  // __PathBuilder__
/**************************  END  PathBuilder.h **************************/

/*******************************************************************************
 * MapUI : Faust User Interface.
 *
 * This class creates:
 * - a map of 'labels' and zones for each UI item.
 * - a map of unique 'shortname' (built so that they never collide) and zones for each UI item
 * - a map of complete hierarchical 'paths' and zones for each UI item
 *
 * Simple 'labels', 'shortname' and complete 'paths' (to fully discriminate between possible same
 * 'labels' at different location in the UI hierachy) can be used to access a given parameter.
 ******************************************************************************/

class FAUST_API MapUI : public UI, public PathBuilder
{
    
    protected:
    
        // Label zone map
        std::map<std::string, FAUSTFLOAT*> fLabelZoneMap;
    
        // Shortname zone map
        std::map<std::string, FAUSTFLOAT*> fShortnameZoneMap;
    
        // Full path map
        std::map<std::string, FAUSTFLOAT*> fPathZoneMap;
    
        void addZoneLabel(const std::string& label, FAUSTFLOAT* zone)
        {
            std::string path = buildPath(label);
            fFullPaths.push_back(path);
            fPathZoneMap[path] = zone;
            fLabelZoneMap[label] = zone;
        }
    
    public:
        
        MapUI() {}
        virtual ~MapUI() {}
        
        // -- widget's layouts
        void openTabBox(const char* label)
        {
            pushLabel(label);
        }
        void openHorizontalBox(const char* label)
        {
            pushLabel(label);
        }
        void openVerticalBox(const char* label)
        {
            pushLabel(label);
        }
        void closeBox()
        {
            if (popLabel()) {
                // Shortnames can be computed when all fullnames are known
                computeShortNames();
                // Fill 'shortname' map
                for (const auto& it : fFullPaths) {
                    fShortnameZoneMap[fFull2Short[it]] = fPathZoneMap[it];
                }
            }
        }
        
        // -- active widgets
        void addButton(const char* label, FAUSTFLOAT* zone)
        {
            addZoneLabel(label, zone);
        }
        void addCheckButton(const char* label, FAUSTFLOAT* zone)
        {
            addZoneLabel(label, zone);
        }
        void addVerticalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT fmin, FAUSTFLOAT fmax, FAUSTFLOAT step)
        {
            addZoneLabel(label, zone);
        }
        void addHorizontalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT fmin, FAUSTFLOAT fmax, FAUSTFLOAT step)
        {
            addZoneLabel(label, zone);
        }
        void addNumEntry(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT fmin, FAUSTFLOAT fmax, FAUSTFLOAT step)
        {
            addZoneLabel(label, zone);
        }
        
        // -- passive widgets
        void addHorizontalBargraph(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT fmin, FAUSTFLOAT fmax)
        {
            addZoneLabel(label, zone);
        }
        void addVerticalBargraph(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT fmin, FAUSTFLOAT fmax)
        {
            addZoneLabel(label, zone);
        }
    
        // -- soundfiles
        virtual void addSoundfile(const char* label, const char* filename, Soundfile** sf_zone) {}
        
        // -- metadata declarations
        virtual void declare(FAUSTFLOAT* zone, const char* key, const char* val)
        {}
    
        //-------------------------------------------------------------------------------
        // Public API
        //-------------------------------------------------------------------------------
    
        /**
         * Set the param value.
         *
         * @param str - the UI parameter label/shortname/path
         * @param value - the UI parameter value
         *
         */
        void setParamValue(const std::string& str, FAUSTFLOAT value)
        {
            if (fPathZoneMap.find(str) != fPathZoneMap.end()) {
                *fPathZoneMap[str] = value;
            } else if (fShortnameZoneMap.find(str) != fShortnameZoneMap.end()) {
                *fShortnameZoneMap[str] = value;
            } else if (fLabelZoneMap.find(str) != fLabelZoneMap.end()) {
                *fLabelZoneMap[str] = value;
            } else {
                fprintf(stderr, "ERROR : setParamValue '%s' not found\n", str.c_str());
            }
        }
        
        /**
         * Return the param value.
         *
         * @param str - the UI parameter label/shortname/path
         *
         * @return the param value.
         */
        FAUSTFLOAT getParamValue(const std::string& str)
        {
            if (fPathZoneMap.find(str) != fPathZoneMap.end()) {
                return *fPathZoneMap[str];
            } else if (fShortnameZoneMap.find(str) != fShortnameZoneMap.end()) {
                return *fShortnameZoneMap[str];
            } else if (fLabelZoneMap.find(str) != fLabelZoneMap.end()) {
                return *fLabelZoneMap[str];
            } else {
                fprintf(stderr, "ERROR : getParamValue '%s' not found\n", str.c_str());
                return 0;
            }
        }
    
        // map access 
        std::map<std::string, FAUSTFLOAT*>& getFullpathMap() { return fPathZoneMap; }
        std::map<std::string, FAUSTFLOAT*>& getShortnameMap() { return fShortnameZoneMap; }
        std::map<std::string, FAUSTFLOAT*>& getLabelMap() { return fLabelZoneMap; }
            
        /**
         * Return the number of parameters in the UI.
         *
         * @return the number of parameters
         */
        int getParamsCount() { return int(fPathZoneMap.size()); }
        
        /**
         * Return the param path.
         *
         * @param index - the UI parameter index
         *
         * @return the param path
         */
        std::string getParamAddress(int index)
        {
            if (index < 0 || index > int(fPathZoneMap.size())) {
                return "";
            } else {
                auto it = fPathZoneMap.begin();
                while (index-- > 0 && it++ != fPathZoneMap.end()) {}
                return it->first;
            }
        }
        
        const char* getParamAddress1(int index)
        {
            if (index < 0 || index > int(fPathZoneMap.size())) {
                return nullptr;
            } else {
                auto it = fPathZoneMap.begin();
                while (index-- > 0 && it++ != fPathZoneMap.end()) {}
                return it->first.c_str();
            }
        }
    
        /**
         * Return the param shortname.
         *
         * @param index - the UI parameter index
         *
         * @return the param shortname
         */
        std::string getParamShortname(int index)
        {
            if (index < 0 || index > int(fShortnameZoneMap.size())) {
                return "";
            } else {
                auto it = fShortnameZoneMap.begin();
                while (index-- > 0 && it++ != fShortnameZoneMap.end()) {}
                return it->first;
            }
        }
        
        const char* getParamShortname1(int index)
        {
            if (index < 0 || index > int(fShortnameZoneMap.size())) {
                return nullptr;
            } else {
                auto it = fShortnameZoneMap.begin();
                while (index-- > 0 && it++ != fShortnameZoneMap.end()) {}
                return it->first.c_str();
            }
        }
    
        /**
         * Return the param label.
         *
         * @param index - the UI parameter index
         *
         * @return the param label
         */
        std::string getParamLabel(int index)
        {
            if (index < 0 || index > int(fLabelZoneMap.size())) {
                return "";
            } else {
                auto it = fLabelZoneMap.begin();
                while (index-- > 0 && it++ != fLabelZoneMap.end()) {}
                return it->first;
            }
        }
        
        const char* getParamLabel1(int index)
        {
            if (index < 0 || index > int(fLabelZoneMap.size())) {
                return nullptr;
            } else {
                auto it = fLabelZoneMap.begin();
                while (index-- > 0 && it++ != fLabelZoneMap.end()) {}
                return it->first.c_str();
            }
        }
    
        /**
         * Return the param path.
         *
         * @param zone - the UI parameter memory zone
         *
         * @return the param path
         */
        std::string getParamAddress(FAUSTFLOAT* zone)
        {
            for (const auto& it : fPathZoneMap) {
                if (it.second == zone) return it.first;
            }
            return "";
        }
    
        /**
         * Return the param memory zone.
         *
         * @param zone - the UI parameter label/shortname/path
         *
         * @return the param path
         */
        FAUSTFLOAT* getParamZone(const std::string& str)
        {
            if (fPathZoneMap.find(str) != fPathZoneMap.end()) {
                return fPathZoneMap[str];
            } else if (fShortnameZoneMap.find(str) != fShortnameZoneMap.end()) {
                return fShortnameZoneMap[str];
            } else if (fLabelZoneMap.find(str) != fLabelZoneMap.end()) {
                return fLabelZoneMap[str];
            }
            return nullptr;
        }
    
        /**
         * Return the param memory zone.
         *
         * @param zone - the UI parameter index
         *
         * @return the param path
         */
        FAUSTFLOAT* getParamZone(int index)
        {
            if (index < 0 || index > int(fPathZoneMap.size())) {
                return nullptr;
            } else {
                auto it = fPathZoneMap.begin();
                while (index-- > 0 && it++ != fPathZoneMap.end()) {}
                return it->second;
            }
        }
    
        static bool endsWith(const std::string& str, const std::string& end)
        {
            size_t l1 = str.length();
            size_t l2 = end.length();
            return (l1 >= l2) && (0 == str.compare(l1 - l2, l2, end));
        }
    
};

#endif // FAUST_MAPUI_H
/**************************  END  MapUI.h **************************/
/************************** BEGIN dsp-adapter.h *************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ************************************************************************/

#ifndef __dsp_adapter__
#define __dsp_adapter__

#ifndef _WIN32
#include <alloca.h>
#endif
#include <string.h>
#include <cmath>
#include <assert.h>
#include <stdio.h>


// Adapts a DSP for a different number of inputs/outputs
class dsp_adapter : public decorator_dsp {
    
    private:
    
        FAUSTFLOAT** fAdaptedInputs;
        FAUSTFLOAT** fAdaptedOutputs;
        int fHWInputs;
        int fHWOutputs;
        int fBufferSize;
    
        void adaptBuffers(FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            for (int i = 0; i < fHWInputs; i++) {
                fAdaptedInputs[i] = inputs[i];
            }
            for (int i = 0; i < fHWOutputs; i++) {
                fAdaptedOutputs[i] = outputs[i];
            }
        }
    
    public:
    
        dsp_adapter(dsp* dsp, int hw_inputs, int hw_outputs, int buffer_size):decorator_dsp(dsp)
        {
            fHWInputs = hw_inputs;
            fHWOutputs = hw_outputs;
            fBufferSize = buffer_size;
            
            fAdaptedInputs = new FAUSTFLOAT*[dsp->getNumInputs()];
            for (int i = 0; i < dsp->getNumInputs() - fHWInputs; i++) {
                fAdaptedInputs[i + fHWInputs] = new FAUSTFLOAT[buffer_size];
                memset(fAdaptedInputs[i + fHWInputs], 0, sizeof(FAUSTFLOAT) * buffer_size);
            }
            
            fAdaptedOutputs = new FAUSTFLOAT*[dsp->getNumOutputs()];
            for (int i = 0; i < dsp->getNumOutputs() - fHWOutputs; i++) {
                fAdaptedOutputs[i + fHWOutputs] = new FAUSTFLOAT[buffer_size];
                memset(fAdaptedOutputs[i + fHWOutputs], 0, sizeof(FAUSTFLOAT) * buffer_size);
            }
        }
    
        virtual ~dsp_adapter()
        {
            for (int i = 0; i < fDSP->getNumInputs() - fHWInputs; i++) {
                delete [] fAdaptedInputs[i + fHWInputs];
            }
            delete [] fAdaptedInputs;
            
            for (int i = 0; i < fDSP->getNumOutputs() - fHWOutputs; i++) {
                delete [] fAdaptedOutputs[i + fHWOutputs];
            }
            delete [] fAdaptedOutputs;
        }
    
        virtual int getNumInputs() { return fHWInputs; }
        virtual int getNumOutputs() { return fHWOutputs; }
    
        virtual dsp_adapter* clone() { return new dsp_adapter(fDSP->clone(), fHWInputs, fHWOutputs, fBufferSize); }
    
        virtual void compute(double date_usec, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            adaptBuffers(inputs, outputs);
            fDSP->compute(date_usec, count, fAdaptedInputs, fAdaptedOutputs);
        }
    
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            adaptBuffers(inputs, outputs);
            fDSP->compute(count, fAdaptedInputs, fAdaptedOutputs);
        }
};

// Adapts a DSP for a different sample size
template <typename REAL_INT, typename REAL_EXT>
class dsp_sample_adapter : public decorator_dsp {
    
    private:
    
        REAL_INT** fAdaptedInputs;
        REAL_INT** fAdaptedOutputs;
    
        void adaptInputBuffers(int count, FAUSTFLOAT** inputs)
        {
            for (int chan = 0; chan < fDSP->getNumInputs(); chan++) {
                for (int frame = 0; frame < count; frame++) {
                    fAdaptedInputs[chan][frame] = REAL_INT(reinterpret_cast<REAL_EXT**>(inputs)[chan][frame]);
                }
            }
        }
    
        void adaptOutputsBuffers(int count, FAUSTFLOAT** outputs)
        {
            for (int chan = 0; chan < fDSP->getNumOutputs(); chan++) {
                for (int frame = 0; frame < count; frame++) {
                    reinterpret_cast<REAL_EXT**>(outputs)[chan][frame] = REAL_EXT(fAdaptedOutputs[chan][frame]);
                }
            }
        }
    
    public:
    
        dsp_sample_adapter(dsp* dsp):decorator_dsp(dsp)
        {
            fAdaptedInputs = new REAL_INT*[dsp->getNumInputs()];
            for (int i = 0; i < dsp->getNumInputs(); i++) {
                fAdaptedInputs[i] = new REAL_INT[4096];
            }
            
            fAdaptedOutputs = new REAL_INT*[dsp->getNumOutputs()];
            for (int i = 0; i < dsp->getNumOutputs(); i++) {
                fAdaptedOutputs[i] = new REAL_INT[4096];
            }
        }
    
        virtual ~dsp_sample_adapter()
        {
            for (int i = 0; i < fDSP->getNumInputs(); i++) {
                delete [] fAdaptedInputs[i];
            }
            delete [] fAdaptedInputs;
            
            for (int i = 0; i < fDSP->getNumOutputs(); i++) {
                delete [] fAdaptedOutputs[i];
            }
            delete [] fAdaptedOutputs;
        }
    
        virtual dsp_sample_adapter* clone() { return new dsp_sample_adapter(fDSP->clone()); }
    
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            assert(count <= 4096);
            adaptInputBuffers(count, inputs);
            // DSP base class uses FAUSTFLOAT** type, so reinterpret_cast has to be used even if the real DSP uses REAL_INT
            fDSP->compute(count, reinterpret_cast<FAUSTFLOAT**>(fAdaptedInputs), reinterpret_cast<FAUSTFLOAT**>(fAdaptedOutputs));
            adaptOutputsBuffers(count, outputs);
        }
    
        virtual void compute(double date_usec, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            assert(count <= 4096);
            adaptInputBuffers(count, inputs);
            // DSP base class uses FAUSTFLOAT** type, so reinterpret_cast has to be used even if the real DSP uses REAL_INT
            fDSP->compute(date_usec, count, reinterpret_cast<FAUSTFLOAT**>(fAdaptedInputs), reinterpret_cast<FAUSTFLOAT**>(fAdaptedOutputs));
            adaptOutputsBuffers(count, outputs);
        }
};

// Template used to specialize double parameters expressed as NUM/DENOM
template <int NUM, int DENOM>
struct Double {
    static constexpr double value() { return double(NUM)/double(DENOM); }
};

// Base class for filters
template <class fVslider0, int fVslider1>
struct Filter {
    inline int getFactor() { return fVslider1; }
};

// Identity filter: copy input to output
template <class fVslider0, int fVslider1>
struct Identity : public Filter<fVslider0, fVslider1> {
    inline int getFactor() { return fVslider1; }
    
    inline void compute(int count, FAUSTFLOAT* input0, FAUSTFLOAT* output0)
    {
        memcpy(output0, input0, count * sizeof(FAUSTFLOAT));
    }
};

// Generated with process = fi.lowpass(3, ma.SR*hslider("FCFactor", 0.4, 0.4, 0.5, 0.01)/hslider("Factor", 2, 2, 8, 1));
template <class fVslider0, int fVslider1, typename REAL>
struct LowPass3 : public Filter<fVslider0, fVslider1> {
    
    REAL fVec0[2];
    REAL fRec1[2];
    REAL fRec0[3];
    
    inline REAL LowPass3_faustpower2_f(REAL value)
    {
        return (value * value);
    }
    
    LowPass3()
    {
        for (int l0 = 0; (l0 < 2); l0 = (l0 + 1)) {
            fVec0[l0] = 0.0;
        }
        for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
            fRec1[l1] = 0.0;
        }
        for (int l2 = 0; (l2 < 3); l2 = (l2 + 1)) {
            fRec0[l2] = 0.0;
        }
    }
    
    inline void compute(int count, FAUSTFLOAT* input0, FAUSTFLOAT* output0)
    {
        // Computed at template specialization time
        REAL fSlow0 = std::tan((3.1415926535897931 * (REAL(fVslider0::value()) / REAL(fVslider1))));
        REAL fSlow1 = (1.0 / fSlow0);
        REAL fSlow2 = (1.0 / (((fSlow1 + 1.0000000000000002) / fSlow0) + 1.0));
        REAL fSlow3 = (1.0 / (fSlow1 + 1.0));
        REAL fSlow4 = (1.0 - fSlow1);
        REAL fSlow5 = (((fSlow1 + -1.0000000000000002) / fSlow0) + 1.0);
        REAL fSlow6 = (2.0 * (1.0 - (1.0 / LowPass3_faustpower2_f(fSlow0))));
        // Computed at runtime
        for (int i = 0; (i < count); i = (i + 1)) {
            REAL fTemp0 = REAL(input0[i]);
            fVec0[0] = fTemp0;
            fRec1[0] = (0.0 - (fSlow3 * ((fSlow4 * fRec1[1]) - (fTemp0 + fVec0[1]))));
            fRec0[0] = (fRec1[0] - (fSlow2 * ((fSlow5 * fRec0[2]) + (fSlow6 * fRec0[1]))));
            output0[i] = FAUSTFLOAT((fSlow2 * (fRec0[2] + (fRec0[0] + (2.0 * fRec0[1])))));
            fVec0[1] = fVec0[0];
            fRec1[1] = fRec1[0];
            fRec0[2] = fRec0[1];
            fRec0[1] = fRec0[0];
        }
    }
};

// Generated with process = fi.lowpass(4, ma.SR*hslider("FCFactor", 0.4, 0.4, 0.5, 0.01)/hslider("Factor", 2, 2, 8, 1));
template <class fVslider0, int fVslider1, typename REAL>
struct LowPass4 : public Filter<fVslider0, fVslider1> {
    
    REAL fRec1[3];
    REAL fRec0[3];
    
    inline REAL LowPass4_faustpower2_f(REAL value)
    {
        return (value * value);
    }
    
    LowPass4()
    {
        for (int l0 = 0; (l0 < 3); l0 = (l0 + 1)) {
            fRec1[l0] = 0.0f;
        }
        for (int l1 = 0; (l1 < 3); l1 = (l1 + 1)) {
            fRec0[l1] = 0.0f;
        }
    }
    
    inline void compute(int count, FAUSTFLOAT* input0, FAUSTFLOAT* output0)
    {
        // Computed at template specialization time
        REAL fSlow0 = std::tan((3.1415926535897931 * (REAL(fVslider0::value()) / REAL(fVslider1))));
        REAL fSlow1 = (1.0 / fSlow0);
        REAL fSlow2 = (1.0 / (((fSlow1 + 0.76536686473017945) / fSlow0) + 1.0));
        REAL fSlow3 = (1.0 / (((fSlow1 + 1.8477590650225735) / fSlow0) + 1.0));
        REAL fSlow4 = (((fSlow1 + -1.8477590650225735) / fSlow0) + 1.0);
        REAL fSlow5 = (2.0 * (1.0 - (1.0 / LowPass4_faustpower2_f(fSlow0))));
        REAL fSlow6 = (((fSlow1 + -0.76536686473017945) / fSlow0) + 1.0);
        // Computed at runtime
        for (int i = 0; (i < count); i = (i + 1)) {
            fRec1[0] = (REAL(input0[i]) - (fSlow3 * ((fSlow4 * fRec1[2]) + (fSlow5 * fRec1[1]))));
            fRec0[0] = ((fSlow3 * (fRec1[2] + (fRec1[0] + (2.0 * fRec1[1])))) - (fSlow2 * ((fSlow6 * fRec0[2]) + (fSlow5 * fRec0[1]))));
            output0[i] = FAUSTFLOAT((fSlow2 * (fRec0[2] + (fRec0[0] + (2.0 * fRec0[1])))));
            fRec1[2] = fRec1[1];
            fRec1[1] = fRec1[0];
            fRec0[2] = fRec0[1];
            fRec0[1] = fRec0[0];
        }
    }
};

// Generated with process = fi.lowpass3e(ma.SR*hslider("FCFactor", 0.4, 0.4, 0.5, 0.01)/hslider("Factor", 2, 2, 8, 1));
template <class fVslider0, int fVslider1, typename REAL>
struct LowPass3e : public Filter<fVslider0, fVslider1> {
    
    REAL fRec1[3];
    REAL fVec0[2];
    REAL fRec0[2];
    
    inline REAL LowPass3e_faustpower2_f(REAL value)
    {
        return (value * value);
    }
    
    LowPass3e()
    {
        for (int l0 = 0; (l0 < 3); l0 = (l0 + 1)) {
            fRec1[l0] = 0.0;
        }
        for (int l1 = 0; (l1 < 2); l1 = (l1 + 1)) {
            fVec0[l1] = 0.0;
        }
        for (int l2 = 0; (l2 < 2); l2 = (l2 + 1)) {
            fRec0[l2] = 0.0;
        }
    }
    
    inline void compute(int count, FAUSTFLOAT* input0, FAUSTFLOAT* output0)
    {
        // Computed at template specialization time
        REAL fSlow0 = std::tan((3.1415926535897931 * (REAL(fVslider0::value()) / REAL(fVslider1))));
        REAL fSlow1 = (1.0 / fSlow0);
        REAL fSlow2 = (1.0 / (fSlow1 + 0.82244590899881598));
        REAL fSlow3 = (0.82244590899881598 - fSlow1);
        REAL fSlow4 = (1.0 / (((fSlow1 + 0.80263676416103003) / fSlow0) + 1.4122708937742039));
        REAL fSlow5 = LowPass3e_faustpower2_f(fSlow0);
        REAL fSlow6 = (0.019809144837788999 / fSlow5);
        REAL fSlow7 = (fSlow6 + 1.1615164189826961);
        REAL fSlow8 = (((fSlow1 + -0.80263676416103003) / fSlow0) + 1.4122708937742039);
        REAL fSlow9 = (2.0 * (1.4122708937742039 - (1.0 / fSlow5)));
        REAL fSlow10 = (2.0 * (1.1615164189826961 - fSlow6));
        // Computed at runtime
        for (int i = 0; (i < count); i = (i + 1)) {
            fRec1[0] = (REAL(input0[i]) - (fSlow4 * ((fSlow8 * fRec1[2]) + (fSlow9 * fRec1[1]))));
            REAL fTemp0 = (fSlow4 * (((fSlow7 * fRec1[0]) + (fSlow10 * fRec1[1])) + (fSlow7 * fRec1[2])));
            fVec0[0] = fTemp0;
            fRec0[0] = (0.0 - (fSlow2 * ((fSlow3 * fRec0[1]) - (fTemp0 + fVec0[1]))));
            output0[i] = FAUSTFLOAT(fRec0[0]);
            fRec1[2] = fRec1[1];
            fRec1[1] = fRec1[0];
            fVec0[1] = fVec0[0];
            fRec0[1] = fRec0[0];
        }
    }
};

// Generated with process = fi.lowpass6e(ma.SR*hslider("FCFactor", 0.4, 0.4, 0.5, 0.01)/hslider("Factor", 2, 2, 8, 1));
template <class fVslider0, int fVslider1, typename REAL>
struct LowPass6e : public Filter<fVslider0, fVslider1> {
    
    REAL fRec2[3];
    REAL fRec1[3];
    REAL fRec0[3];
    
    inline REAL LowPass6e_faustpower2_f(REAL value)
    {
        return (value * value);
    }
    
    LowPass6e()
    {
        for (int l0 = 0; (l0 < 3); l0 = (l0 + 1)) {
            fRec2[l0] = 0.0;
        }
        for (int l1 = 0; (l1 < 3); l1 = (l1 + 1)) {
            fRec1[l1] = 0.0;
        }
        for (int l2 = 0; (l2 < 3); l2 = (l2 + 1)) {
            fRec0[l2] = 0.0;
        }
    }
    
    inline void compute(int count, FAUSTFLOAT* input0, FAUSTFLOAT* output0)
    {
        // Computed at template specialization time
        REAL fSlow0 = std::tan((3.1415926535897931 * (REAL(fVslider0::value()) / REAL(fVslider1))));
        REAL fSlow1 = (1.0 / fSlow0);
        REAL fSlow2 = (1.0 / (((fSlow1 + 0.16840487111358901) / fSlow0) + 1.0693584077073119));
        REAL fSlow3 = LowPass6e_faustpower2_f(fSlow0);
        REAL fSlow4 = (1.0 / fSlow3);
        REAL fSlow5 = (fSlow4 + 53.536152954556727);
        REAL fSlow6 = (1.0 / (((fSlow1 + 0.51247864188914105) / fSlow0) + 0.68962136448467504));
        REAL fSlow7 = (fSlow4 + 7.6217312988706034);
        REAL fSlow8 = (1.0 / (((fSlow1 + 0.78241304682164503) / fSlow0) + 0.24529150870616001));
        REAL fSlow9 = (9.9999997054999994e-05 / fSlow3);
        REAL fSlow10 = (fSlow9 + 0.00043322720055500002);
        REAL fSlow11 = (((fSlow1 + -0.78241304682164503) / fSlow0) + 0.24529150870616001);
        REAL fSlow12 = (2.0 * (0.24529150870616001 - fSlow4));
        REAL fSlow13 = (2.0 * (0.00043322720055500002 - fSlow9));
        REAL fSlow14 = (((fSlow1 + -0.51247864188914105) / fSlow0) + 0.68962136448467504);
        REAL fSlow15 = (2.0 * (0.68962136448467504 - fSlow4));
        REAL fSlow16 = (2.0 * (7.6217312988706034 - fSlow4));
        REAL fSlow17 = (((fSlow1 + -0.16840487111358901) / fSlow0) + 1.0693584077073119);
        REAL fSlow18 = (2.0 * (1.0693584077073119 - fSlow4));
        REAL fSlow19 = (2.0 * (53.536152954556727 - fSlow4));
        // Computed at runtime
        for (int i = 0; (i < count); i = (i + 1)) {
            fRec2[0] = (REAL(input0[i]) - (fSlow8 * ((fSlow11 * fRec2[2]) + (fSlow12 * fRec2[1]))));
            fRec1[0] = ((fSlow8 * (((fSlow10 * fRec2[0]) + (fSlow13 * fRec2[1])) + (fSlow10 * fRec2[2]))) - (fSlow6 * ((fSlow14 * fRec1[2]) + (fSlow15 * fRec1[1]))));
            fRec0[0] = ((fSlow6 * (((fSlow7 * fRec1[0]) + (fSlow16 * fRec1[1])) + (fSlow7 * fRec1[2]))) - (fSlow2 * ((fSlow17 * fRec0[2]) + (fSlow18 * fRec0[1]))));
            output0[i] = FAUSTFLOAT((fSlow2 * (((fSlow5 * fRec0[0]) + (fSlow19 * fRec0[1])) + (fSlow5 * fRec0[2]))));
            fRec2[2] = fRec2[1];
            fRec2[1] = fRec2[0];
            fRec1[2] = fRec1[1];
            fRec1[1] = fRec1[0];
            fRec0[2] = fRec0[1];
            fRec0[1] = fRec0[0];
        }
    }
};

// A "si.bus(N)" like hard-coded class
struct dsp_bus : public dsp {
    
    int fChannels;
    int fSampleRate;
    
    dsp_bus(int channels):fChannels(channels), fSampleRate(-1)
    {}
    
    virtual int getNumInputs() { return fChannels; }
    virtual int getNumOutputs() { return fChannels; }
    
    virtual int getSampleRate() { return fSampleRate; }
    
    virtual void buildUserInterface(UI* ui_interface) {}
    virtual void init(int sample_rate)
    {
        //classInit(sample_rate);
        instanceInit(sample_rate);
    }
    
    virtual void instanceInit(int sample_rate)
    {
        fSampleRate = sample_rate;
        instanceConstants(sample_rate);
        instanceResetUserInterface();
        instanceClear();
    }
    
    virtual void instanceConstants(int sample_rate) {}
    virtual void instanceResetUserInterface() {}
    virtual void instanceClear() {}
    
    virtual dsp* clone() { return new dsp_bus(fChannels); }
    
    virtual void metadata(Meta* m) {}
    
    virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
    {
        for (int chan = 0; chan < fChannels; chan++) {
            memcpy(outputs[chan], inputs[chan], sizeof(FAUSTFLOAT) * count);
        }
    }
    
    virtual void compute(double /*date_usec*/, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
    {
        compute(count, inputs, outputs);
    }
    
};

// Base class for sample-rate adapter
template <typename FILTER>
class sr_sampler : public decorator_dsp {
    
    protected:
    
        std::vector<FILTER> fInputLowPass;
        std::vector<FILTER> fOutputLowPass;
    
        inline int getFactor() { return this->fOutputLowPass[0].getFactor(); }
    
    public:
    
        sr_sampler(dsp* dsp):decorator_dsp(dsp)
        {
            for (int chan = 0; chan < fDSP->getNumInputs(); chan++) {
                fInputLowPass.push_back(FILTER());
            }
            for (int chan = 0; chan < fDSP->getNumOutputs(); chan++) {
                fOutputLowPass.push_back(FILTER());
            }
        }
};

// Down sample-rate adapter
template <typename FILTER>
class dsp_down_sampler : public sr_sampler<FILTER> {
    
    public:
    
        dsp_down_sampler(dsp* dsp):sr_sampler<FILTER>(dsp)
        {}
    
        virtual void init(int sample_rate)
        {
            this->fDSP->init(sample_rate / this->getFactor());
        }
    
        virtual void instanceInit(int sample_rate)
        {
            this->fDSP->instanceInit(sample_rate / this->getFactor());
        }
    
        virtual void instanceConstants(int sample_rate)
        {
            this->fDSP->instanceConstants(sample_rate / this->getFactor());
        }
    
        virtual dsp_down_sampler* clone() { return new dsp_down_sampler(decorator_dsp::clone()); }
    
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            int real_count = count / this->getFactor();
            
            // Adapt inputs
            FAUSTFLOAT** fInputs = (FAUSTFLOAT**)alloca(this->fDSP->getNumInputs() * sizeof(FAUSTFLOAT*));
            for (int chan = 0; chan < this->fDSP->getNumInputs(); chan++) {
                // Lowpass filtering in place on 'inputs'
                this->fInputLowPass[chan].compute(count, inputs[chan], inputs[chan]);
                // Allocate fInputs with 'real_count' frames
                fInputs[chan] = (FAUSTFLOAT*)alloca(sizeof(FAUSTFLOAT) * real_count);
                // Decimate
                for (int frame = 0; frame < real_count; frame++) {
                    fInputs[chan][frame] = inputs[chan][frame * this->getFactor()];
                }
            }
            
            // Allocate fOutputs with 'real_count' frames
            FAUSTFLOAT** fOutputs = (FAUSTFLOAT**)alloca(this->fDSP->getNumOutputs() * sizeof(FAUSTFLOAT*));
            for (int chan = 0; chan < this->fDSP->getNumOutputs(); chan++) {
                fOutputs[chan] = (FAUSTFLOAT*)alloca(sizeof(FAUSTFLOAT) * real_count);
            }
            
            // Compute at lower rate
            this->fDSP->compute(real_count, fInputs, fOutputs);
            
            // Adapt outputs
            for (int chan = 0; chan < this->fDSP->getNumOutputs(); chan++) {
                // Puts zeros
                memset(outputs[chan], 0, sizeof(FAUSTFLOAT) * count);
                for (int frame = 0; frame < real_count; frame++) {
                    // Copy one sample every 'DownFactor'
                    // Apply volume
                    //outputs[chan][frame * this->getFactor()] = fOutputs[chan][frame] * this->getFactor();
                    outputs[chan][frame * this->getFactor()] = fOutputs[chan][frame];
                }
                // Lowpass filtering in place on 'outputs'
                this->fOutputLowPass[chan].compute(count, outputs[chan], outputs[chan]);
            }
        }
    
        virtual void compute(double /*date_usec*/, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) { compute(count, inputs, outputs); }
};

// Up sample-rate adapter
template <typename FILTER>
class dsp_up_sampler : public sr_sampler<FILTER> {
    
    public:
    
        dsp_up_sampler(dsp* dsp):sr_sampler<FILTER>(dsp)
        {}
    
        virtual void init(int sample_rate)
        {
            this->fDSP->init(sample_rate * this->getFactor());
        }
    
        virtual void instanceInit(int sample_rate)
        {
            this->fDSP->instanceInit(sample_rate * this->getFactor());
        }
    
        virtual void instanceConstants(int sample_rate)
        {
            this->fDSP->instanceConstants(sample_rate * this->getFactor());
        }
    
        virtual dsp_up_sampler* clone() { return new dsp_up_sampler(decorator_dsp::clone()); }
    
        virtual void compute(int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs)
        {
            int real_count = count * this->getFactor();
            
            // Adapt inputs
            FAUSTFLOAT** fInputs = (FAUSTFLOAT**)alloca(this->fDSP->getNumInputs() * sizeof(FAUSTFLOAT*));
            
            for (int chan = 0; chan < this->fDSP->getNumInputs(); chan++) {
                // Allocate fInputs with 'real_count' frames
                fInputs[chan] = (FAUSTFLOAT*)alloca(sizeof(FAUSTFLOAT) * real_count);
                // Puts zeros
                memset(fInputs[chan], 0, sizeof(FAUSTFLOAT) * real_count);
                for (int frame = 0; frame < count; frame++) {
                    // Copy one sample every 'UpFactor'
                    fInputs[chan][frame * this->getFactor()] = inputs[chan][frame];
                }
                // Lowpass filtering in place on 'fInputs'
                this->fInputLowPass[chan].compute(real_count, fInputs[chan], fInputs[chan]);
            }
            
            // Allocate fOutputs with 'real_count' frames
            FAUSTFLOAT** fOutputs = (FAUSTFLOAT**)alloca(this->fDSP->getNumOutputs() * sizeof(FAUSTFLOAT*));
            
            for (int chan = 0; chan < this->fDSP->getNumOutputs(); chan++) {
                fOutputs[chan] = (FAUSTFLOAT*)alloca(sizeof(FAUSTFLOAT) * real_count);
            }
            
            // Compute at upper rate
            this->fDSP->compute(real_count, fInputs, fOutputs);
            
            // Adapt outputs
            for (int chan = 0; chan < this->fDSP->getNumOutputs(); chan++) {
                // Lowpass filtering in place on 'fOutputs'
                this->fOutputLowPass[chan].compute(real_count, fOutputs[chan], fOutputs[chan]);
                // Decimate
                for (int frame = 0; frame < count; frame++) {
                    // Apply volume
                    //outputs[chan][frame] = fOutputs[chan][frame * this->getFactor()] * this->getFactor();
                    outputs[chan][frame] = fOutputs[chan][frame * this->getFactor()];
                }
            }
        }
    
        virtual void compute(double /*date_usec*/, int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) { compute(count, inputs, outputs); }
};

// Create a UP/DS + Filter adapted DSP
template <typename REAL>
dsp* createSRAdapter(dsp* DSP, int ds = 0, int us = 0, int filter = 0)
{
    if (ds > 0) {
        switch (filter) {
            case 0:
                if (ds == 2) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 2>>(DSP);
                } else if (ds == 3) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 3>>(DSP);
                } else if (ds == 4) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 4>>(DSP);
                } else if (ds == 8) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 8>>(DSP);
                } else if (ds == 16) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 16>>(DSP);
                } else if (ds == 32) {
                    return new dsp_down_sampler<Identity<Double<1,1>, 32>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : ds factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 1:
                if (ds == 2) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 2, REAL>>(DSP);
                } else if (ds == 3) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 3, REAL>>(DSP);
                } else if (ds == 4) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 4, REAL>>(DSP);
                } else if (ds == 8) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 8, REAL>>(DSP);
                } else if (ds == 16) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 16, REAL>>(DSP);
                } else if (ds == 32) {
                    return new dsp_down_sampler<LowPass3<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : ds factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 2:
                if (ds == 2) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 2, REAL>>(DSP);
                } else if (ds == 3) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 3, REAL>>(DSP);
                } else if (ds == 4) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 4, REAL>>(DSP);
                } else if (ds == 8) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 8, REAL>>(DSP);
                } else if (ds == 16) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 16, REAL>>(DSP);
                } else if (ds == 32) {
                    return new dsp_down_sampler<LowPass4<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : ds factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 3:
                if (ds == 2) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 2, REAL>>(DSP);
                } else if (ds == 3) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 3, REAL>>(DSP);
                } else if (ds == 4) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 4, REAL>>(DSP);
                } else if (ds == 8) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 8, REAL>>(DSP);
                } else if (ds == 16) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 16, REAL>>(DSP);
                } else if (ds == 32) {
                    return new dsp_down_sampler<LowPass3e<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : ds factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 4:
                if (ds == 2) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 2, REAL>>(DSP);
                } else if (ds == 3) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 3, REAL>>(DSP);
                } else if (ds == 4) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 4, REAL>>(DSP);
                } else if (ds == 8) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 8, REAL>>(DSP);
                } else if (ds == 16) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 16, REAL>>(DSP);
                } else if (ds == 32) {
                    return new dsp_down_sampler<LowPass6e<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : ds factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            default:
                fprintf(stderr, "ERROR : filter type must be in [0..4] range\n");
                assert(false);
                return nullptr;
        }
    } else if (us > 0) {
        
        switch (filter) {
            case 0:
                if (us == 2) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 2>>(DSP);
                } else if (us == 3) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 3>>(DSP);
                } else if (us == 4) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 4>>(DSP);
                } else if (us == 8) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 8>>(DSP);
                } else if (us == 16) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 16>>(DSP);
                } else if (us == 32) {
                    return new dsp_up_sampler<Identity<Double<1,1>, 32>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : us factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 1:
                if (us == 2) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 2, REAL>>(DSP);
                } else if (us == 3) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 3, REAL>>(DSP);
                } else if (us == 4) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 4, REAL>>(DSP);
                } else if (us == 8) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 8, REAL>>(DSP);
                } else if (us == 16) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 16, REAL>>(DSP);
                } else if (us == 32) {
                    return new dsp_up_sampler<LowPass3<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : us factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 2:
                if (us == 2) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 2, REAL>>(DSP);
                } else if (us == 3) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 3, REAL>>(DSP);
                } else if (us == 4) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 4, REAL>>(DSP);
                } else if (us == 8) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 8, REAL>>(DSP);
                } else if (us == 16) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 16, REAL>>(DSP);
                } else if (us == 32) {
                    return new dsp_up_sampler<LowPass4<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : us factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 3:
                if (us == 2) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 2, REAL>>(DSP);
                } else if (us == 3) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 3, REAL>>(DSP);
                } else if (us == 4) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 4, REAL>>(DSP);
                } else if (us == 8) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 8, REAL>>(DSP);
                } else if (us == 16) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 16, REAL>>(DSP);
                } else if (us == 32) {
                    return new dsp_up_sampler<LowPass3e<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : us factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            case 4:
                if (us == 2) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 2, REAL>>(DSP);
                } else if (us == 3) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 3, REAL>>(DSP);
                } else if (us == 4) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 4, REAL>>(DSP);
                } else if (us == 8) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 8, REAL>>(DSP);
                } else if (us == 16) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 16, REAL>>(DSP);
                } else if (us == 32) {
                    return new dsp_up_sampler<LowPass6e<Double<45,100>, 32, REAL>>(DSP);
                } else {
                    fprintf(stderr, "ERROR : us factor type must be in [2..32] range\n");
                    assert(false);
                    return nullptr;
                }
            default:
                fprintf(stderr, "ERROR : filter type must be in [0..4] range\n");
                assert(false);
                return nullptr;
        }
    } else {
        return DSP;
    }
}
    
#endif
/************************** END dsp-adapter.h **************************/

// number of vectors in BIG buffer (should exceed cache)
#define NBV 4096
#define BENCH_SAMPLE_RATE 44100.0

template <typename VAL_TYPE>
void FAUSTBENCH_LOG(VAL_TYPE val)
{
    const char* log = getenv("FAUSTBENCH_LOG");
    if (log && (strcasecmp(log, "on") == 0)) {
        std::ofstream gFaustbenchLog;
        gFaustbenchLog.open("Faustbench.csv", std::ofstream::app);
        gFaustbenchLog << val << std::endl;
    }
}

/*
    A class to do do timing measurements
*/

template <typename REAL>
class time_bench_real {
    
    typedef std::vector<uint64_t>::const_iterator vtype;
    
    protected:
    
        int fMeasure;
        int fCount;
        int fSkip;
    
        // These values are used to determine the number of ticks in a second
        uint64_t fFirstRDTSC;
        uint64_t fLastRDTSC;
    
        // These tables contains the last fCount in ticks
        uint64_t* fStarts;
        uint64_t* fStops;
    
        struct timeval fTv1;
        struct timeval fTv2;
    
        /**
         * Returns the number of clock cycles elapsed since the last reset of the processor
         */
        uint64_t getTicks()
        {
        #if defined(__x86_64__)
            union {
                uint32_t i32[2];
                uint64_t i64;
            } count;
            __asm__ __volatile__("rdtsc" : "=a" (count.i32[0]), "=d" (count.i32[1]));
            return count.i64;
        #else
            timespec res;
            clock_gettime(CLOCK_MONOTONIC_RAW, &res);
            return static_cast<uint64_t>(res.tv_sec) * 1e9 + static_cast<uint64_t>(res.tv_nsec);
        #endif
        }

        /**
         * return the number of RDTSC ticks per seconds
         */
        double rdtscpersec()
        {
            // If the environment variable CLOCKSPERSEC is defined, we use it instead of our own measurement
            char* str = getenv("CLOCKSPERSEC");
            if (str) {
                int64_t cps = int64_t(atoll(str));
                if (cps > 1000000000) {
                    return cps;
                }
            }
            return double(fLastRDTSC - fFirstRDTSC)
                / (((double(fTv2.tv_sec) * 1000000. + double(fTv2.tv_usec)) - (double(fTv1.tv_sec) * 1000000. + double(fTv1.tv_usec)))
                / 1000000.);
        }
  
        /**
         * Converts a duration, expressed in RDTSC ticks, into seconds
         */
        double rdtsc2sec(uint64_t clk)
        {
            return double(clk) / rdtscpersec();
        }
        
        double rdtsc2sec(double clk)
        {
            return clk / rdtscpersec();
        }
    
        /**
         * Converts RDTSC ticks into MBytes/seconds according to the
         * number of frames processed during the period, the number of channels
         * and sizeof(REAL) bytes samples
         */
        double megapersec(int frames, int chans, uint64_t clk)
        {
            return (double(frames) * double(chans) * double(sizeof(REAL))) / (1024. * 1024. * rdtsc2sec(clk));
        }
        
        /**
         * Compute the mean value of a vector of measures
         */
        uint64_t meanValue(vtype a, vtype b)
        {
            uint64_t r = 0;
            unsigned int n = 0;
            while (a != b) { r += *a++; n++; }
            return (n > 0) ? r/n : 0;
        }
    
        /**
         * Compute the relative standard deviation of a vector of measures
         */
        double standardDeviation(vtype a, vtype b)
        {
            double mean = meanValue(a, b);
            double sum_sd = 0;
            unsigned int n = 0;
            while (a != b) {
                sum_sd += std::pow(mean - double(*a++), 2.0);
                n++;
            }
            return (n > 0) ? ((std::sqrt(sum_sd/double(n)) * 100)/mean) : 0;
        }
  
    public:
    
        time_bench_real(int count, int skip)
        {
            fSkip = skip;
            fCount = count;
            fMeasure = 0;
            fFirstRDTSC = 0;
            fLastRDTSC = 0;
            fStarts = new uint64_t[fCount];
            fStops = new uint64_t[fCount];
        }
    
        virtual ~time_bench_real()
        {
            delete [] fStarts;
            delete [] fStops;
        }
    
        void startMeasure() { fStarts[fMeasure % fCount] = getTicks(); }
    
        void stopMeasure() { fStops[fMeasure % fCount] = getTicks(); fMeasure++; }
        
        void openMeasure()
        {
            struct timezone tz;
            gettimeofday(&fTv1, &tz);
            fFirstRDTSC = getTicks();
            fMeasure = 0;
        }
        
        void closeMeasure()
        {
            struct timezone tz;
            gettimeofday(&fTv2, &tz);
            fLastRDTSC = getTicks();
        }
    
        double measureDurationUsec()
        {
            return ((double(fTv2.tv_sec) * 1000000. + double(fTv2.tv_usec)) - (double(fTv1.tv_sec) * 1000000. + double(fTv1.tv_usec)));
        }
    
        /**
         *  Returns best estimation
         */
        std::pair<double, double> getStats(int bsize, int ichans, int ochans)
        {
            assert(fMeasure > fCount);
            std::vector<uint64_t> V(fCount);
            for (int i = 0; i < fCount; i++) {
                V[i] = fStops[i] - fStarts[i];
            }
            sort(V.begin(), V.end());
            
            // Mean and standard deviation of 50 best values (gives relatively stable results)
            uint64_t meavalx = meanValue(V.begin(), V.begin() + 50);
            double sd = standardDeviation(V.begin(), V.begin() + 50);
            return std::make_pair(megapersec(bsize, ichans + ochans, meavalx), sd);
        }

        /**
         * Print the median value (in Megabytes/second) of fCount throughputs measurements
         */
        void printStats(const char* applname, int bsize, int ichans, int ochans)
        {
            assert(fMeasure > fCount);
            std::vector<uint64_t> V(fCount);
            for (int i = 0; i < fCount; i++) {
                V[i] = fStops[i] - fStarts[i];
            }
            sort(V.begin(), V.end());
            
            // Mean of 10 best values (gives relatively stable results)
            uint64_t meaval00 = meanValue(V.begin(), V.begin() + 5);
            uint64_t meaval25 = meanValue(V.begin() + fCount / 4 - 2, V.begin() + fCount / 4 + 3);
            uint64_t meaval50 = meanValue(V.begin() + fCount / 2 - 2, V.begin() + fCount / 2 + 3);
            uint64_t meaval75 = meanValue(V.begin() + 3 * fCount / 4 - 2, V.begin() + 3 * fCount / 4 + 3);
            uint64_t meaval100 = meanValue(V.end() - 5, V.end());
            
            // Printing
            fprintf(stdout, "%\t%f\t%f\t%f\t%f\t%f\n", applname,
                    megapersec(bsize, ichans+ochans, meaval00),
                    megapersec(bsize, ichans+ochans, meaval25),
                    megapersec(bsize, ichans+ochans, meaval50),
                    megapersec(bsize, ichans+ochans, meaval75),
                    megapersec(bsize, ichans+ochans, meaval100));
        }
    
        bool isRunning() { return (fMeasure <= (fCount + fSkip)); }
    
        int getCount()
        {
            return fMeasure;
        }

};

/*
 A class to randomly change control values
 */

struct RandomControlUI : public MapUI {
    
    struct Range {
        const char* fLabel;
        FAUSTFLOAT* fZone;
        FAUSTFLOAT fInit;
        FAUSTFLOAT fMin;
        FAUSTFLOAT fMax;
        Range(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init = 0, FAUSTFLOAT min = 0, FAUSTFLOAT max = 0)
        :fLabel(label), fZone(zone), fInit(init), fMin(min), fMax(max)
        {}
    };
    
    std::vector<Range> fControls;
    
    RandomControlUI()
    {
        /* initialize random seed: */
        srand(time(NULL));
    }
    
    virtual void addButton(const char* label, FAUSTFLOAT* zone)
    {
        MapUI::addButton(label, zone);
        fControls.push_back(Range(label, zone, 1, 0, 1));
    }
    virtual void addCheckButton(const char* label, FAUSTFLOAT* zone)
    {
        MapUI::addCheckButton(label, zone);
        fControls.push_back(Range(label, zone, 1, 0, 1));
    }
    virtual void addVerticalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
    {
         MapUI::addVerticalSlider(label, zone, init, min, max, step);
        fControls.push_back(Range(label, zone, init, min, max));
    }
    virtual void addHorizontalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
    {
        MapUI::addHorizontalSlider(label, zone, init, min, max, step);
        fControls.push_back(Range(label, zone, init, min, max));
    }
    virtual void addNumEntry(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step)
    {
        MapUI::addNumEntry(label, zone, init, min, max, step);
        fControls.push_back(Range(label, zone, init, min, max));
    }
    
    void update()
    {
        for (const auto& it : fControls) {
            *it.fZone = it.fMin + (FAUSTFLOAT(rand())/FAUSTFLOAT(RAND_MAX)) * std::abs(it.fMax - it.fMin);
        }
    }
    
    void display()
    {
        if (fControls.size()) fprintf(stdout, "--------- RandomControlUI ---------\n");
        for (const auto& it : fControls) {
            fprintf(stdout, "Path: \"%s\" min: %f max: %f cur: %f\n", getParamAddress(it.fZone).c_str(), it.fMin, it.fMax, *it.fZone);
        }
    }
};

/*
A class to measure DSP CPU use
*/

template <typename REAL>
class measure_dsp_real : public decorator_dsp {
    
    protected:
    
        REAL** fInputs;
        REAL** fAllInputs;
        REAL** fOutputs;
        REAL** fAllOutputs;
        time_bench_real<REAL>* fBench;
        int fBufferSize;
        int fInputIndex;
        int fOutputIndex;
        int fCount;
        bool fControl;
        RandomControlUI fRandomUI;
    
        void init()
        {
            fDSP->init(BENCH_SAMPLE_RATE);
            fDSP->buildUserInterface(&fRandomUI);
            
            fInputIndex = 0;
            fOutputIndex = 0;
            
            fInputs = new REAL*[fDSP->getNumInputs()];
            fAllInputs = new REAL*[fDSP->getNumInputs()];
            for (int i = 0; i < fDSP->getNumInputs(); i++) {
                fAllInputs[i] = new REAL[fBufferSize * NBV];
                fInputs[i] = fAllInputs[i];
                // Write noise in inputs (to avoid 'speedup' effect due to null values)
                int R0_0 = 0;
                for (int j = 0; j < fBufferSize * NBV; j++) {
                    int R0temp0 = (12345 + (1103515245 * R0_0));
                    fAllInputs[i][j] = REAL(4.656613e-10f * R0temp0);
                    R0_0 = R0temp0;
                }
            }
            
            fOutputs = new REAL*[fDSP->getNumOutputs()];
            fAllOutputs = new REAL*[fDSP->getNumOutputs()];
            for (int i = 0; i < fDSP->getNumOutputs(); i++) {
                fAllOutputs[i] = new REAL[fBufferSize * NBV];
                fOutputs[i] = fAllOutputs[i];
                // Write zero in outputs
                memset(fAllOutputs[i], 0, sizeof(REAL) * fBufferSize * NBV);
            }
        }
    
        bool setRealtimePriority()
        {
            struct passwd* pw;
            struct sched_param param;
            int policy;
            uid_t uid = getuid();
            pw = getpwnam("root");
            setuid(pw->pw_uid);
            
            int err = pthread_getschedparam(pthread_self(), &policy, &param);
            if (err != 0) {
                fprintf(stderr, "setRealtimePriority : pthread_getschedparam res = %d\n", err);
            }
            policy = SCHED_RR;
            param.sched_priority = 80;
            err = pthread_setschedparam(pthread_self(), policy, &param);
            if (err != 0) {
                fprintf(stderr, "setRealtimePriority : pthread_setschedparam res = %d\n", err);
            }
            
            setuid(uid);
            return (err != -1);
        }
    
    public:
    
        /**
         * Constructor.
         *
         * @param dsp - the dsp to be measured.
         * @param buffer_size - the buffer size used when calling 'computeAll'
         * @param count - the number of audio cycles used in 'computeAll'
         * @param trace - whether to log the trace
         * @param control - whether to activate random changes of all control values at each cycle
         * @param ds - downsampling factor
         * @param us - upsampling factor
         * @param filter - filter type
         *
         */
        measure_dsp_real(dsp* dsp,
                        int buffer_size,
                        int count,
                        bool trace = true,
                        bool control = false,
                        int ds = 0,
                        int us = 0,
                        int filter = 0)
            :decorator_dsp(createSRAdapter<REAL>(dsp, ds, us, filter)), fBufferSize(buffer_size), fCount(count), fControl(control)
        {
            init();
            fBench = new time_bench_real<REAL>(fCount, 10);
        }
    
        /**
         * Constructor.
         *
         * @param dsp - the dsp to be measured.
         * @param buffer_size - the buffer size used when calling 'computeAll'
         * @param duration_in_sec - the wanted duration used in 'computeAll'
         * @param trace - whether to log the trace
         * @param control - whether to activate random changes of all control values at each cycle
         * @param ds - downsampling factor
         * @param us - upsampling factor
         * @param filter - filter type
         *
         */
        measure_dsp_real(dsp* dsp,
                        int buffer_size,
                        double duration_in_sec,
                        bool trace = true,
                        bool control = false,
                        int ds = 0,
                        int us = 0,
                        int filter = 0)
            :decorator_dsp(createSRAdapter<REAL>(dsp, ds, us, filter)), fBufferSize(buffer_size), fControl(control)
        {
            init();
            
            // Creates a first time_bench_real object to estimate the proper 'count' number of measure to do later
            fBench = new time_bench_real<REAL>(1000, 10);
            measure();
            double duration = fBench->measureDurationUsec();
            if (trace) {
                fprintf(stdout, "Duration %f\n",  (duration / 1e6));
                if (control) fprintf(stdout, "Random control is on\n");
            }
            fCount = int(1000 * (duration_in_sec * 1e6 / duration));
            delete fBench;
            
            // Then allocate final time_bench_real object with proper 'count' parameter
            fBench = new time_bench_real<REAL>(fCount, 10);
        }
    
        virtual ~measure_dsp_real()
        {
            for (int i = 0; i < fDSP->getNumInputs(); i++) {
                delete [] fAllInputs[i];
            }
            delete [] fInputs;
            delete [] fAllInputs;
            
            for (int i = 0; i < fDSP->getNumOutputs(); i++) {
                delete [] fAllOutputs[i];
            }
            delete [] fOutputs;
            delete [] fAllOutputs;
            
            delete fBench;
            // DSP is deallocated by the decorator_dsp class.
        }
    
        /**
         *  Measure the duration of the compute call
         */
        virtual void compute(int count, REAL** inputs, REAL** outputs)
        {
            AVOIDDENORMALS;
            // Possibly update all controllers
            if (fControl) fRandomUI.update();
            // Only measure the 'compute' method
            fBench->startMeasure();
            fDSP->compute(count, reinterpret_cast<FAUSTFLOAT**>(inputs), reinterpret_cast<FAUSTFLOAT**>(outputs));
            fBench->stopMeasure();
        }
    
        virtual void compute(double date_usec, int count, REAL** inputs, REAL** outputs)
        {
            compute(count, inputs, outputs);
        }
    
        /**
         *  Measure the duration of 'count' calls to compute
         */
        void computeAll()
        {
            do {
                for (int i = 0; i < fDSP->getNumInputs(); i++) {
                    REAL* allinputs = fAllInputs[i];
                    fInputs[i] = &allinputs[fInputIndex * fBufferSize];
                    fInputIndex = (1 + fInputIndex) % NBV;
                }
                for (int i = 0; i < fDSP->getNumOutputs(); i++) {
                    REAL* alloutputs = fAllOutputs[i];
                    fOutputs[i] = &alloutputs[fOutputIndex * fBufferSize];
                    fOutputIndex = (1 + fOutputIndex) % NBV;
                }
                compute(0, fBufferSize, fInputs, fOutputs);
            } while (fBench->isRunning());
        }
    
        /**
         *  Initialize measure datas
         */
        void openMeasure() { fBench->openMeasure(); }
    
        /**
         *  Terminate measurement
         */
        void closeMeasure() { fBench->closeMeasure(); }
    
        double measureDurationUsec()
        {
            return fBench->measureDurationUsec();
        }
    
        void measure()
        {
            setRealtimePriority();
            openMeasure();
            computeAll();
            closeMeasure();
        }
    
        /**
         *  Returns best estimation
         */
        std::pair<double, double> getStats()
        {
            return fBench->getStats(fBufferSize, fDSP->getNumInputs(), fDSP->getNumOutputs());
        }
    
        /**
         * Print the median value (in Megabytes/second) of fCount throughputs measurements
         */
        void printStats(const char* applname)
        {
            fBench->printStats(applname, fBufferSize, fDSP->getNumInputs(), fDSP->getNumOutputs());
        }
    
        bool isRunning() { return fBench->isRunning(); }
    
        float getCPULoad()
        {
            return (fBench->measureDurationUsec() / 1000.0 * BENCH_SAMPLE_RATE) / (double(fBench->getCount()) * double(fBufferSize) * 1000.0);
        }
    
        int getCount() { return fCount; }
    
};

struct measure_dsp : measure_dsp_real<FAUSTFLOAT> {

    measure_dsp(dsp* dsp,
                int buffer_size,
                double duration_in_sec,
                bool trace = true,
                bool control = false)
        :measure_dsp_real(dsp, buffer_size, duration_in_sec, trace, control)
    {}
    virtual~ measure_dsp()
    {}
    
};

#endif
/************************** END dsp-bench.h **************************/
/************************** BEGIN meta.h *******************************
 FAUST Architecture File
 Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 GNU Lesser General Public License for more details.
 
 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 
 EXCEPTION : As a special exception, you may create a larger work
 that contains this FAUST architecture section and distribute
 that work under terms of your choice, so long as this FAUST
 architecture section is not modified.
 ************************************************************************/

#ifndef __meta__
#define __meta__


/**
 The base class of Meta handler to be used in dsp::metadata(Meta* m) method to retrieve (key, value) metadata.
 */
struct FAUST_API Meta {
    virtual ~Meta() {}
    virtual void declare(const char* key, const char* value) = 0;
};

#endif
/**************************  END  meta.h **************************/
/************************** BEGIN misc.h *******************************
FAUST Architecture File
Copyright (C) 2003-2022 GRAME, Centre National de Creation Musicale
---------------------------------------------------------------------
This program is free software; you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published by
the Free Software Foundation; either version 2.1 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.

EXCEPTION : As a special exception, you may create a larger work
that contains this FAUST architecture section and distribute
that work under terms of your choice, so long as this FAUST
architecture section is not modified.
***************************************************************************/

#ifndef __misc__
#define __misc__

#include <algorithm>
#include <map>
#include <cstdlib>
#include <string.h>
#include <fstream>
#include <string>


struct MY_Meta : Meta, std::map<const char*, const char*>
{
    void declare(const char* key, const char* value) { (*this)[key] = value; }
};

static int lsr(int x, int n) { return int(((unsigned int)x) >> n); }

static int int2pow2(int x) { int r = 0; while ((1<<r) < x) r++; return r; }

static long lopt(char* argv[], const char* name, long def)
{
    for (int i = 0; argv[i]; i++) if (!strcmp(argv[i], name)) return std::atoi(argv[i+1]);
    return def;
}

static long lopt1(int argc, char* argv[], const char* longname, const char* shortname, long def)
{
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i-1], shortname) == 0 || strcmp(argv[i-1], longname) == 0) {
            return atoi(argv[i]);
        }
    }
    return def;
}

static const char* lopts(char* argv[], const char* name, const char* def)
{
    for (int i = 0; argv[i]; i++) if (!strcmp(argv[i], name)) return argv[i+1];
    return def;
}

static const char* lopts1(int argc, char* argv[], const char* longname, const char* shortname, const char* def)
{
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i-1], shortname) == 0 || strcmp(argv[i-1], longname) == 0) {
            return argv[i];
        }
    }
    return def;
}

static bool isopt(char* argv[], const char* name)
{
    for (int i = 0; argv[i]; i++) if (!strcmp(argv[i], name)) return true;
    return false;
}

static std::string pathToContent(const std::string& path)
{
    std::ifstream file(path.c_str(), std::ifstream::binary);
    
    file.seekg(0, file.end);
    int size = int(file.tellg());
    file.seekg(0, file.beg);
    
    // And allocate buffer to that a single line can be read...
    char* buffer = new char[size + 1];
    file.read(buffer, size);
    
    // Terminate the string
    buffer[size] = 0;
    std::string result = buffer;
    file.close();
    delete [] buffer;
    return result;
}

#endif

/**************************  END  misc.h **************************/

using namespace std;

template <typename REAL>
static pair<double, double> bench(dsp* dsp, const string& name, int run, int buffer_size, bool is_control)
{
    measure_dsp_real<REAL> mes(dsp, buffer_size, 5., is_control);  // Buffer_size and duration in sec of measure
    for (int i = 0; i < run; i++) {
        mes.measure();
        cout << name << " : " << mes.getStats() << " MBytes/sec (DSP CPU % : " << (mes.getCPULoad() * 100) << " at " << BENCH_SAMPLE_RATE << " Hz)" << endl;
        FAUSTBENCH_LOG<double>(mes.getStats());
    }
    return make_pair(mes.getStats(), mes.getCPULoad());
}

/******************************************************************************
 *******************************************************************************
 
 VECTOR INTRINSICS
 
 *******************************************************************************
 *******************************************************************************/


/********************END ARCHITECTURE SECTION (part 1/2)****************/

/**************************BEGIN USER SECTION **************************/

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS mydsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

class mydspSIG0 {
	
  private:
	
	int iVec2[2];
	int iRec62[2];
	
  public:
	
	int getNumInputsmydspSIG0() {
		return 0;
	}
	int getNumOutputsmydspSIG0() {
		return 1;
	}
	
	void instanceInitmydspSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec62[l7] = 0;
		}
	}
	
	void fillmydspSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec62[0] = (iVec2[1] + iRec62[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec62[0]));
			iVec2[1] = iVec2[0];
			iRec62[1] = iRec62[0];
		}
	}

};

static mydspSIG0* newmydspSIG0() { return (mydspSIG0*)new mydspSIG0(); }
static void deletemydspSIG0(mydspSIG0* dsp) { delete dsp; }

static float mydsp_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0mydspSIG0[65536];
static float mydsp_faustpower3_f(float value) {
	return value * value * value;
}
static float mydsp_faustpower4_f(float value) {
	return value * value * value * value;
}

class mydsp : public dsp {
	
 private:
	
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fRec1[2];
	FAUSTFLOAT fCheckbox0;
	float fConst3;
	float fRec0[2];
	int iVec1[2];
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fHslider1;
	float fRec3[2];
	float fConst4;
	float fConst8;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst21;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst34;
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst42;
	float fConst43;
	float fConst47;
	float fConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fConst56;
	float fConst60;
	float fConst62;
	float fConst63;
	float fConst64;
	float fConst65;
	float fConst66;
	float fConst67;
	float fConst68;
	float fConst69;
	float fConst73;
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst78;
	float fConst79;
	float fConst80;
	float fConst81;
	float fConst82;
	float fConst86;
	float fConst88;
	float fConst89;
	float fConst90;
	float fConst91;
	float fConst92;
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst99;
	float fConst101;
	float fConst102;
	float fConst103;
	float fConst104;
	float fConst105;
	float fConst106;
	float fConst107;
	float fConst108;
	float fConst112;
	float fConst114;
	float fConst115;
	float fConst116;
	float fConst117;
	float fConst118;
	float fConst119;
	float fConst120;
	float fConst121;
	float fConst125;
	float fConst127;
	float fConst128;
	float fConst129;
	float fConst130;
	float fConst131;
	float fConst132;
	float fConst133;
	float fConst134;
	float fConst138;
	float fConst140;
	float fConst141;
	float fConst142;
	float fConst143;
	float fConst144;
	float fConst145;
	float fConst146;
	float fConst147;
	float fConst151;
	float fConst153;
	float fConst154;
	float fConst155;
	float fConst156;
	float fConst157;
	float fConst158;
	float fConst159;
	float fConst160;
	float fConst164;
	float fConst166;
	float fConst167;
	float fConst168;
	float fConst169;
	float fConst170;
	float fConst171;
	float fConst172;
	float fConst173;
	float fConst177;
	float fConst179;
	float fConst180;
	float fConst181;
	float fConst182;
	float fConst183;
	float fConst184;
	float fConst185;
	float fConst186;
	float fConst190;
	float fConst192;
	float fConst193;
	float fConst194;
	float fConst195;
	float fConst196;
	float fConst197;
	float fConst198;
	float fConst199;
	float fConst203;
	float fConst205;
	float fConst206;
	float fConst207;
	float fConst208;
	float fConst209;
	float fConst210;
	float fConst211;
	float fConst212;
	float fConst216;
	float fConst218;
	float fConst219;
	float fConst220;
	float fConst221;
	float fConst222;
	float fConst223;
	float fConst224;
	float fConst225;
	float fConst229;
	float fConst231;
	float fConst232;
	float fConst233;
	float fConst234;
	float fConst235;
	float fConst236;
	float fConst237;
	float fConst238;
	float fConst239;
	FAUSTFLOAT fHslider2;
	float fRec61[2];
	float fConst240;
	FAUSTFLOAT fHslider3;
	float fRec64[2];
	float fRec63[2];
	FAUSTFLOAT fHslider4;
	float fRec65[2];
	FAUSTFLOAT fHslider5;
	float fRec66[2];
	FAUSTFLOAT fHslider6;
	float fRec67[2];
	float fRec69[2];
	FAUSTFLOAT fHslider7;
	float fRec71[2];
	float fRec68[3];
	float fRec72[3];
	float fRec73[3];
	float fRec74[3];
	float fRec75[3];
	FAUSTFLOAT fHslider8;
	float fRec76[2];
	FAUSTFLOAT fButton0;
	float fRec77[2];
	FAUSTFLOAT fHslider9;
	float fRec78[2];
	FAUSTFLOAT fHslider10;
	float fRec80[2];
	FAUSTFLOAT fCheckbox1;
	FAUSTFLOAT fCheckbox2;
	FAUSTFLOAT fCheckbox3;
	FAUSTFLOAT fCheckbox4;
	FAUSTFLOAT fCheckbox5;
	FAUSTFLOAT fCheckbox6;
	FAUSTFLOAT fCheckbox7;
	FAUSTFLOAT fCheckbox8;
	FAUSTFLOAT fCheckbox9;
	FAUSTFLOAT fCheckbox10;
	FAUSTFLOAT fCheckbox11;
	FAUSTFLOAT fCheckbox12;
	FAUSTFLOAT fCheckbox13;
	FAUSTFLOAT fCheckbox14;
	FAUSTFLOAT fCheckbox15;
	FAUSTFLOAT fCheckbox16;
	FAUSTFLOAT fCheckbox17;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fHslider13;
	FAUSTFLOAT fHslider14;
	FAUSTFLOAT fHslider15;
	FAUSTFLOAT fHslider16;
	FAUSTFLOAT fHslider17;
	FAUSTFLOAT fHslider18;
	FAUSTFLOAT fHslider19;
	FAUSTFLOAT fHslider20;
	FAUSTFLOAT fHslider21;
	FAUSTFLOAT fHslider22;
	FAUSTFLOAT fHslider23;
	FAUSTFLOAT fHslider24;
	FAUSTFLOAT fHslider25;
	FAUSTFLOAT fHslider26;
	float fRec82[2];
	FAUSTFLOAT fHslider27;
	FAUSTFLOAT fHslider28;
	FAUSTFLOAT fHslider29;
	FAUSTFLOAT fHslider30;
	FAUSTFLOAT fHslider31;
	FAUSTFLOAT fHslider32;
	FAUSTFLOAT fHslider33;
	FAUSTFLOAT fHslider34;
	FAUSTFLOAT fHslider35;
	FAUSTFLOAT fHslider36;
	FAUSTFLOAT fHslider37;
	FAUSTFLOAT fHslider38;
	FAUSTFLOAT fHslider39;
	FAUSTFLOAT fHslider40;
	FAUSTFLOAT fHslider41;
	FAUSTFLOAT fHslider42;
	float fRec83[2];
	FAUSTFLOAT fHslider43;
	float fRec85[2];
	float fRec84[2];
	FAUSTFLOAT fHslider44;
	float fRec87[2];
	FAUSTFLOAT fHslider45;
	FAUSTFLOAT fHslider46;
	FAUSTFLOAT fHslider47;
	FAUSTFLOAT fHslider48;
	FAUSTFLOAT fHslider49;
	FAUSTFLOAT fHslider50;
	FAUSTFLOAT fHslider51;
	FAUSTFLOAT fHslider52;
	FAUSTFLOAT fHslider53;
	FAUSTFLOAT fHslider54;
	FAUSTFLOAT fHslider55;
	FAUSTFLOAT fHslider56;
	FAUSTFLOAT fHslider57;
	FAUSTFLOAT fHslider58;
	FAUSTFLOAT fHslider59;
	FAUSTFLOAT fHslider60;
	float fRec88[2];
	FAUSTFLOAT fHslider61;
	float fRec89[2];
	float fRec86[2];
	FAUSTFLOAT fHslider62;
	float fRec92[2];
	FAUSTFLOAT fHslider63;
	float fRec93[2];
	float fRec91[2];
	float fRec90[2];
	FAUSTFLOAT fHslider64;
	float fRec95[2];
	float fRec94[2];
	float fRec81[3];
	float fRec79[3];
	FAUSTFLOAT fHslider65;
	float fRec96[2];
	FAUSTFLOAT fHslider66;
	float fRec97[2];
	FAUSTFLOAT fCheckbox18;
	FAUSTFLOAT fCheckbox19;
	FAUSTFLOAT fCheckbox20;
	FAUSTFLOAT fCheckbox21;
	FAUSTFLOAT fCheckbox22;
	FAUSTFLOAT fCheckbox23;
	FAUSTFLOAT fCheckbox24;
	FAUSTFLOAT fCheckbox25;
	FAUSTFLOAT fCheckbox26;
	FAUSTFLOAT fCheckbox27;
	FAUSTFLOAT fCheckbox28;
	FAUSTFLOAT fCheckbox29;
	FAUSTFLOAT fCheckbox30;
	FAUSTFLOAT fCheckbox31;
	FAUSTFLOAT fCheckbox32;
	FAUSTFLOAT fCheckbox33;
	FAUSTFLOAT fCheckbox34;
	FAUSTFLOAT fHslider67;
	FAUSTFLOAT fHslider68;
	FAUSTFLOAT fHslider69;
	FAUSTFLOAT fHslider70;
	FAUSTFLOAT fHslider71;
	FAUSTFLOAT fHslider72;
	FAUSTFLOAT fHslider73;
	FAUSTFLOAT fHslider74;
	FAUSTFLOAT fHslider75;
	FAUSTFLOAT fHslider76;
	FAUSTFLOAT fHslider77;
	FAUSTFLOAT fHslider78;
	FAUSTFLOAT fHslider79;
	FAUSTFLOAT fHslider80;
	FAUSTFLOAT fHslider81;
	FAUSTFLOAT fHslider82;
	float fRec98[2];
	FAUSTFLOAT fHslider83;
	FAUSTFLOAT fHslider84;
	FAUSTFLOAT fHslider85;
	FAUSTFLOAT fHslider86;
	FAUSTFLOAT fHslider87;
	FAUSTFLOAT fHslider88;
	FAUSTFLOAT fHslider89;
	FAUSTFLOAT fHslider90;
	FAUSTFLOAT fHslider91;
	FAUSTFLOAT fHslider92;
	FAUSTFLOAT fHslider93;
	FAUSTFLOAT fHslider94;
	FAUSTFLOAT fHslider95;
	FAUSTFLOAT fHslider96;
	FAUSTFLOAT fHslider97;
	FAUSTFLOAT fHslider98;
	float fRec99[2];
	FAUSTFLOAT fHslider99;
	float fRec100[2];
	FAUSTFLOAT fHslider100;
	float fRec102[2];
	FAUSTFLOAT fVslider0;
	float fRec106[2];
	FAUSTFLOAT fVslider1;
	float fRec108[2];
	float fRec107[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fVslider2;
	float fRec109[2];
	FAUSTFLOAT fCheckbox35;
	FAUSTFLOAT fHslider101;
	float fRec110[2];
	FAUSTFLOAT fHslider102;
	FAUSTFLOAT fHslider103;
	FAUSTFLOAT fHslider104;
	FAUSTFLOAT fHslider105;
	FAUSTFLOAT fHslider106;
	FAUSTFLOAT fHslider107;
	FAUSTFLOAT fHslider108;
	FAUSTFLOAT fHslider109;
	FAUSTFLOAT fHslider110;
	FAUSTFLOAT fHslider111;
	FAUSTFLOAT fHslider112;
	FAUSTFLOAT fHslider113;
	FAUSTFLOAT fHslider114;
	FAUSTFLOAT fHslider115;
	FAUSTFLOAT fHslider116;
	FAUSTFLOAT fHslider117;
	float fRec111[2];
	FAUSTFLOAT fHslider118;
	float fRec112[2];
	float fRec105[2];
	float fRec104[2];
	FAUSTFLOAT fHslider119;
	float fRec115[2];
	float fRec114[2];
	float fRec113[2];
	float fConst241;
	float fRec117[2];
	float fRec116[2];
	FAUSTFLOAT fHslider120;
	float fRec119[2];
	FAUSTFLOAT fHslider121;
	float fRec120[2];
	float fConst242;
	float fRec118[2];
	float fConst244;
	float fConst245;
	float fRec127[2];
	float fRec128[2];
	int iRec129[2];
	float fRec126[2];
	float fConst247;
	float fConst248;
	float fRec125[2];
	float fRec124[2];
	float fRec123[2];
	float fRec122[2];
	float fRec121[2];
	float fRec103[3];
	float fRec101[3];
	FAUSTFLOAT fHslider122;
	float fRec130[2];
	FAUSTFLOAT fHslider123;
	float fRec131[2];
	FAUSTFLOAT fHslider124;
	FAUSTFLOAT fCheckbox36;
	FAUSTFLOAT fCheckbox37;
	FAUSTFLOAT fCheckbox38;
	FAUSTFLOAT fCheckbox39;
	FAUSTFLOAT fCheckbox40;
	FAUSTFLOAT fCheckbox41;
	FAUSTFLOAT fCheckbox42;
	FAUSTFLOAT fCheckbox43;
	FAUSTFLOAT fCheckbox44;
	FAUSTFLOAT fCheckbox45;
	FAUSTFLOAT fCheckbox46;
	FAUSTFLOAT fCheckbox47;
	FAUSTFLOAT fCheckbox48;
	FAUSTFLOAT fCheckbox49;
	FAUSTFLOAT fCheckbox50;
	FAUSTFLOAT fCheckbox51;
	FAUSTFLOAT fCheckbox52;
	float fVec3[2];
	FAUSTFLOAT fHslider125;
	FAUSTFLOAT fHslider126;
	FAUSTFLOAT fHslider127;
	FAUSTFLOAT fHslider128;
	FAUSTFLOAT fHslider129;
	FAUSTFLOAT fHslider130;
	FAUSTFLOAT fHslider131;
	FAUSTFLOAT fHslider132;
	FAUSTFLOAT fHslider133;
	FAUSTFLOAT fHslider134;
	FAUSTFLOAT fHslider135;
	FAUSTFLOAT fHslider136;
	FAUSTFLOAT fHslider137;
	FAUSTFLOAT fHslider138;
	FAUSTFLOAT fHslider139;
	FAUSTFLOAT fHslider140;
	float fRec132[2];
	FAUSTFLOAT fHslider141;
	FAUSTFLOAT fHslider142;
	FAUSTFLOAT fHslider143;
	FAUSTFLOAT fHslider144;
	FAUSTFLOAT fHslider145;
	FAUSTFLOAT fHslider146;
	FAUSTFLOAT fHslider147;
	FAUSTFLOAT fHslider148;
	FAUSTFLOAT fHslider149;
	FAUSTFLOAT fHslider150;
	FAUSTFLOAT fHslider151;
	FAUSTFLOAT fHslider152;
	FAUSTFLOAT fHslider153;
	FAUSTFLOAT fHslider154;
	FAUSTFLOAT fHslider155;
	FAUSTFLOAT fHslider156;
	float fRec133[2];
	FAUSTFLOAT fVslider3;
	float fRec134[2];
	FAUSTFLOAT fVslider4;
	float fRec136[2];
	FAUSTFLOAT fHslider157;
	float fRec139[2];
	FAUSTFLOAT fHslider158;
	FAUSTFLOAT fHslider159;
	FAUSTFLOAT fHslider160;
	FAUSTFLOAT fHslider161;
	FAUSTFLOAT fHslider162;
	FAUSTFLOAT fHslider163;
	FAUSTFLOAT fHslider164;
	FAUSTFLOAT fHslider165;
	FAUSTFLOAT fHslider166;
	FAUSTFLOAT fHslider167;
	FAUSTFLOAT fHslider168;
	FAUSTFLOAT fHslider169;
	FAUSTFLOAT fHslider170;
	FAUSTFLOAT fHslider171;
	FAUSTFLOAT fHslider172;
	FAUSTFLOAT fHslider173;
	float fRec140[2];
	FAUSTFLOAT fVslider5;
	float fRec141[2];
	FAUSTFLOAT fVslider6;
	float fRec143[2];
	float fRec142[2];
	FAUSTFLOAT fVslider7;
	float fRec144[2];
	FAUSTFLOAT fHslider174;
	float fRec146[2];
	FAUSTFLOAT fVslider8;
	float fRec147[2];
	FAUSTFLOAT fVslider9;
	float fRec149[2];
	float fRec148[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fVslider10;
	float fRec150[2];
	FAUSTFLOAT fCheckbox53;
	FAUSTFLOAT fHslider175;
	float fRec151[2];
	float fRec145[2];
	int iRec152[2];
	FAUSTFLOAT fVslider11;
	float fRec153[2];
	float fRec138[2];
	FAUSTFLOAT fVslider12;
	float fRec155[2];
	float fRec154[2];
	float fRec137[3];
	float fRec135[3];
	FAUSTFLOAT fVslider13;
	float fRec156[2];
	FAUSTFLOAT fHslider176;
	float fRec157[2];
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fHslider177;
	float fRec158[2];
	FAUSTFLOAT fCheckbox54;
	FAUSTFLOAT fCheckbox55;
	FAUSTFLOAT fCheckbox56;
	FAUSTFLOAT fCheckbox57;
	FAUSTFLOAT fCheckbox58;
	FAUSTFLOAT fCheckbox59;
	FAUSTFLOAT fCheckbox60;
	FAUSTFLOAT fCheckbox61;
	FAUSTFLOAT fCheckbox62;
	FAUSTFLOAT fCheckbox63;
	FAUSTFLOAT fCheckbox64;
	FAUSTFLOAT fCheckbox65;
	FAUSTFLOAT fCheckbox66;
	FAUSTFLOAT fCheckbox67;
	FAUSTFLOAT fCheckbox68;
	FAUSTFLOAT fCheckbox69;
	FAUSTFLOAT fCheckbox70;
	FAUSTFLOAT fHslider178;
	FAUSTFLOAT fHslider179;
	FAUSTFLOAT fHslider180;
	FAUSTFLOAT fHslider181;
	FAUSTFLOAT fHslider182;
	FAUSTFLOAT fHslider183;
	FAUSTFLOAT fHslider184;
	FAUSTFLOAT fHslider185;
	FAUSTFLOAT fHslider186;
	FAUSTFLOAT fHslider187;
	FAUSTFLOAT fHslider188;
	FAUSTFLOAT fHslider189;
	FAUSTFLOAT fHslider190;
	FAUSTFLOAT fHslider191;
	FAUSTFLOAT fHslider192;
	FAUSTFLOAT fHslider193;
	float fRec159[2];
	FAUSTFLOAT fHslider194;
	FAUSTFLOAT fHslider195;
	FAUSTFLOAT fHslider196;
	FAUSTFLOAT fHslider197;
	FAUSTFLOAT fHslider198;
	FAUSTFLOAT fHslider199;
	FAUSTFLOAT fHslider200;
	FAUSTFLOAT fHslider201;
	FAUSTFLOAT fHslider202;
	FAUSTFLOAT fHslider203;
	FAUSTFLOAT fHslider204;
	FAUSTFLOAT fHslider205;
	FAUSTFLOAT fHslider206;
	FAUSTFLOAT fHslider207;
	FAUSTFLOAT fHslider208;
	FAUSTFLOAT fHslider209;
	float fRec160[2];
	FAUSTFLOAT fHslider210;
	float fRec162[2];
	FAUSTFLOAT fHslider211;
	FAUSTFLOAT fHslider212;
	FAUSTFLOAT fHslider213;
	FAUSTFLOAT fHslider214;
	FAUSTFLOAT fHslider215;
	FAUSTFLOAT fHslider216;
	FAUSTFLOAT fHslider217;
	FAUSTFLOAT fHslider218;
	FAUSTFLOAT fHslider219;
	FAUSTFLOAT fHslider220;
	FAUSTFLOAT fHslider221;
	FAUSTFLOAT fHslider222;
	FAUSTFLOAT fHslider223;
	FAUSTFLOAT fHslider224;
	FAUSTFLOAT fHslider225;
	FAUSTFLOAT fHslider226;
	float fRec163[2];
	FAUSTFLOAT fHslider227;
	float fRec164[2];
	float fRec166[3];
	float fRec165[3];
	float fRec161[3];
	FAUSTFLOAT fHslider228;
	float fRec167[2];
	float fConst249;
	FAUSTFLOAT fCheckbox71;
	FAUSTFLOAT fCheckbox72;
	FAUSTFLOAT fCheckbox73;
	FAUSTFLOAT fCheckbox74;
	FAUSTFLOAT fCheckbox75;
	FAUSTFLOAT fCheckbox76;
	FAUSTFLOAT fCheckbox77;
	FAUSTFLOAT fCheckbox78;
	FAUSTFLOAT fCheckbox79;
	FAUSTFLOAT fCheckbox80;
	FAUSTFLOAT fCheckbox81;
	FAUSTFLOAT fCheckbox82;
	FAUSTFLOAT fCheckbox83;
	FAUSTFLOAT fCheckbox84;
	FAUSTFLOAT fCheckbox85;
	FAUSTFLOAT fCheckbox86;
	FAUSTFLOAT fCheckbox87;
	float fRec168[2];
	FAUSTFLOAT fHslider229;
	float fRec170[2];
	FAUSTFLOAT fHslider230;
	float fRec171[2];
	float fRec169[2];
	FAUSTFLOAT fHslider231;
	float fRec172[2];
	FAUSTFLOAT fHslider232;
	float fRec173[2];
	float fConst252;
	float fConst253;
	float fConst255;
	float fConst257;
	FAUSTFLOAT fHslider233;
	FAUSTFLOAT fHslider234;
	FAUSTFLOAT fHslider235;
	FAUSTFLOAT fHslider236;
	FAUSTFLOAT fHslider237;
	FAUSTFLOAT fHslider238;
	FAUSTFLOAT fHslider239;
	FAUSTFLOAT fHslider240;
	FAUSTFLOAT fHslider241;
	FAUSTFLOAT fHslider242;
	FAUSTFLOAT fHslider243;
	FAUSTFLOAT fHslider244;
	FAUSTFLOAT fHslider245;
	FAUSTFLOAT fHslider246;
	FAUSTFLOAT fHslider247;
	FAUSTFLOAT fHslider248;
	float fRec175[2];
	FAUSTFLOAT fHslider249;
	FAUSTFLOAT fHslider250;
	FAUSTFLOAT fHslider251;
	FAUSTFLOAT fHslider252;
	FAUSTFLOAT fHslider253;
	FAUSTFLOAT fHslider254;
	FAUSTFLOAT fHslider255;
	FAUSTFLOAT fHslider256;
	FAUSTFLOAT fHslider257;
	FAUSTFLOAT fHslider258;
	FAUSTFLOAT fHslider259;
	FAUSTFLOAT fHslider260;
	FAUSTFLOAT fHslider261;
	FAUSTFLOAT fHslider262;
	FAUSTFLOAT fHslider263;
	FAUSTFLOAT fHslider264;
	float fRec176[2];
	float fConst269;
	float fConst274;
	float fConst278;
	float fConst280;
	float fConst281;
	float fConst282;
	FAUSTFLOAT fHslider265;
	float fRec178[2];
	FAUSTFLOAT fHslider266;
	float fRec180[2];
	FAUSTFLOAT fHslider267;
	FAUSTFLOAT fHslider268;
	FAUSTFLOAT fHslider269;
	FAUSTFLOAT fHslider270;
	FAUSTFLOAT fHslider271;
	FAUSTFLOAT fHslider272;
	FAUSTFLOAT fHslider273;
	FAUSTFLOAT fHslider274;
	FAUSTFLOAT fHslider275;
	FAUSTFLOAT fHslider276;
	FAUSTFLOAT fHslider277;
	FAUSTFLOAT fHslider278;
	FAUSTFLOAT fHslider279;
	FAUSTFLOAT fHslider280;
	FAUSTFLOAT fHslider281;
	FAUSTFLOAT fHslider282;
	float fRec181[2];
	FAUSTFLOAT fHslider283;
	float fRec182[2];
	float fRec183[3];
	float fRec179[3];
	float fConst283;
	float fRec184[2];
	float fConst284;
	float fRec185[2];
	float fConst285;
	float fRec186[2];
	float fConst286;
	float fRec187[2];
	float fConst287;
	float fRec188[2];
	float fConst288;
	float fRec189[2];
	float fRec177[5];
	float fConst289;
	float fConst298;
	float fConst301;
	float fConst304;
	float fConst306;
	float fConst307;
	float fConst308;
	float fRec190[5];
	float fConst309;
	float fConst310;
	float fConst311;
	float fRec191[2];
	FAUSTFLOAT fHslider284;
	float fRec193[2];
	FAUSTFLOAT fHslider285;
	float fRec194[2];
	float fRec192[2];
	float fRec174[3];
	float fConst312;
	FAUSTFLOAT fHslider286;
	float fRec195[2];
	float fConst313;
	FAUSTFLOAT fHslider287;
	float fRec196[2];
	FAUSTFLOAT fHslider288;
	float fRec197[2];
	FAUSTFLOAT fHslider289;
	float fRec198[2];
	FAUSTFLOAT fHslider290;
	float fRec199[2];
	FAUSTFLOAT fHslider291;
	float fRec201[2];
	FAUSTFLOAT fHslider292;
	float fRec203[2];
	FAUSTFLOAT fCheckbox88;
	FAUSTFLOAT fCheckbox89;
	FAUSTFLOAT fCheckbox90;
	FAUSTFLOAT fCheckbox91;
	FAUSTFLOAT fCheckbox92;
	FAUSTFLOAT fCheckbox93;
	FAUSTFLOAT fCheckbox94;
	FAUSTFLOAT fCheckbox95;
	FAUSTFLOAT fCheckbox96;
	FAUSTFLOAT fCheckbox97;
	FAUSTFLOAT fCheckbox98;
	FAUSTFLOAT fCheckbox99;
	FAUSTFLOAT fCheckbox100;
	FAUSTFLOAT fCheckbox101;
	FAUSTFLOAT fCheckbox102;
	FAUSTFLOAT fCheckbox103;
	FAUSTFLOAT fCheckbox104;
	FAUSTFLOAT fHslider293;
	FAUSTFLOAT fHslider294;
	FAUSTFLOAT fHslider295;
	FAUSTFLOAT fHslider296;
	FAUSTFLOAT fHslider297;
	FAUSTFLOAT fHslider298;
	FAUSTFLOAT fHslider299;
	FAUSTFLOAT fHslider300;
	FAUSTFLOAT fHslider301;
	FAUSTFLOAT fHslider302;
	FAUSTFLOAT fHslider303;
	FAUSTFLOAT fHslider304;
	FAUSTFLOAT fHslider305;
	FAUSTFLOAT fHslider306;
	FAUSTFLOAT fHslider307;
	FAUSTFLOAT fHslider308;
	float fRec204[2];
	float fConst314;
	float fConst315;
	float fConst316;
	float fConst319;
	float fConst320;
	float fConst322;
	float fConst323;
	float fConst324;
	float fRec207[2];
	float fRec206[3];
	float fConst325;
	float fRec205[3];
	FAUSTFLOAT fHslider309;
	float fRec208[2];
	FAUSTFLOAT fHslider310;
	float fRec211[2];
	FAUSTFLOAT fHslider311;
	FAUSTFLOAT fHslider312;
	FAUSTFLOAT fHslider313;
	FAUSTFLOAT fHslider314;
	FAUSTFLOAT fHslider315;
	FAUSTFLOAT fHslider316;
	FAUSTFLOAT fHslider317;
	FAUSTFLOAT fHslider318;
	FAUSTFLOAT fHslider319;
	FAUSTFLOAT fHslider320;
	FAUSTFLOAT fHslider321;
	FAUSTFLOAT fHslider322;
	FAUSTFLOAT fHslider323;
	FAUSTFLOAT fHslider324;
	FAUSTFLOAT fHslider325;
	FAUSTFLOAT fHslider326;
	float fRec212[2];
	FAUSTFLOAT fHslider327;
	float fRec213[2];
	float fRec210[2];
	float fRec209[2];
	FAUSTFLOAT fHslider328;
	float fRec214[2];
	FAUSTFLOAT fHslider329;
	float fRec216[2];
	float fRec215[2];
	FAUSTFLOAT fHslider330;
	float fRec220[2];
	float fRec219[2];
	FAUSTFLOAT fHslider331;
	float fRec221[2];
	float fRec218[2];
	float fRec217[2];
	FAUSTFLOAT fHslider332;
	float fRec223[2];
	float fRec222[2];
	float fConst326;
	float fRec224[2];
	float fRec202[3];
	float fVec4[2];
	float fRec200[2];
	FAUSTFLOAT fHslider333;
	float fRec225[2];
	FAUSTFLOAT fHslider334;
	float fRec226[2];
	float fConst327;
	float fConst328;
	float fRec60[2];
	float fConst329;
	float fRec59[2];
	float fVec5[2];
	float fRec58[2];
	FAUSTFLOAT fCheckbox105;
	float fRec57[3];
	float fConst331;
	float fConst332;
	float fRec56[3];
	float fConst333;
	float fConst334;
	float fRec55[3];
	float fConst335;
	float fConst336;
	float fRec54[3];
	float fConst338;
	float fConst339;
	float fRec53[3];
	float fConst340;
	float fConst341;
	float fRec52[3];
	float fConst342;
	float fConst343;
	float fRec51[3];
	float fConst345;
	float fConst346;
	float fRec50[3];
	float fConst347;
	float fConst348;
	float fRec49[3];
	float fConst349;
	float fConst350;
	float fRec48[3];
	float fConst352;
	float fConst353;
	float fRec47[3];
	float fConst354;
	float fConst355;
	float fRec46[3];
	float fConst356;
	float fConst357;
	float fRec45[3];
	float fConst359;
	float fConst360;
	float fRec44[3];
	float fConst361;
	float fConst362;
	float fRec43[3];
	float fConst363;
	float fConst364;
	float fRec42[3];
	float fConst366;
	float fConst367;
	float fRec41[3];
	float fConst368;
	float fConst369;
	float fRec40[3];
	float fConst370;
	float fConst371;
	float fRec39[3];
	float fConst373;
	float fConst374;
	float fRec38[3];
	float fConst375;
	float fConst376;
	float fRec37[3];
	float fConst377;
	float fConst378;
	float fRec36[3];
	float fConst380;
	float fConst381;
	float fRec35[3];
	float fConst382;
	float fConst383;
	float fRec34[3];
	float fConst384;
	float fConst385;
	float fRec33[3];
	float fConst387;
	float fConst388;
	float fRec32[3];
	float fConst389;
	float fConst390;
	float fRec31[3];
	float fConst391;
	float fConst392;
	float fRec30[3];
	float fConst394;
	float fConst395;
	float fRec29[3];
	float fConst396;
	float fConst397;
	float fRec28[3];
	float fConst398;
	float fConst399;
	float fRec27[3];
	float fConst401;
	float fConst402;
	float fRec26[3];
	float fConst403;
	float fConst404;
	float fRec25[3];
	float fConst405;
	float fConst406;
	float fRec24[3];
	float fConst408;
	float fConst409;
	float fRec23[3];
	float fConst410;
	float fConst411;
	float fRec22[3];
	float fConst412;
	float fConst413;
	float fRec21[3];
	float fConst415;
	float fConst416;
	float fRec20[3];
	float fConst417;
	float fConst418;
	float fRec19[3];
	float fConst419;
	float fConst420;
	float fRec18[3];
	float fConst422;
	float fConst423;
	float fRec17[3];
	float fConst424;
	float fConst425;
	float fRec16[3];
	float fConst426;
	float fConst427;
	float fRec15[3];
	float fConst429;
	float fConst430;
	float fRec14[3];
	float fConst431;
	float fConst432;
	float fRec13[3];
	float fConst433;
	float fConst434;
	float fRec12[3];
	float fConst436;
	float fConst437;
	float fRec11[3];
	float fConst438;
	float fConst439;
	float fRec10[3];
	float fConst440;
	float fConst441;
	float fRec9[3];
	float fConst443;
	float fConst444;
	float fRec8[3];
	float fConst445;
	float fConst446;
	float fRec7[3];
	float fConst447;
	float fConst448;
	float fRec6[3];
	float fConst450;
	float fConst451;
	float fRec5[3];
	float fConst452;
	float fConst453;
	float fRec4[3];
	float fConst454;
	float fConst455;
	float fRec2[2];
	FAUSTFLOAT fHslider335;
	float fRec227[2];
	FAUSTFLOAT fVbargraph0;
	float fConst456;
	float fConst457;
	float fConst458;
	float fConst459;
	float fConst460;
	float fConst461;
	float fConst462;
	float fConst463;
	float fConst464;
	float fRec231[3];
	float fConst466;
	float fConst467;
	float fRec230[3];
	float fConst469;
	float fConst470;
	float fRec229[3];
	float fConst472;
	float fConst473;
	float fRec228[2];
	FAUSTFLOAT fVbargraph1;
	float fConst474;
	float fConst475;
	float fConst476;
	float fConst477;
	float fConst478;
	float fConst479;
	float fConst480;
	float fConst481;
	float fConst482;
	float fRec235[3];
	float fConst484;
	float fConst485;
	float fRec234[3];
	float fConst487;
	float fConst488;
	float fRec233[3];
	float fConst490;
	float fConst491;
	float fRec232[2];
	FAUSTFLOAT fVbargraph2;
	float fConst492;
	float fConst493;
	float fConst494;
	float fConst495;
	float fConst496;
	float fConst497;
	float fConst498;
	float fConst499;
	float fConst500;
	float fRec239[3];
	float fConst502;
	float fConst503;
	float fRec238[3];
	float fConst505;
	float fConst506;
	float fRec237[3];
	float fConst508;
	float fConst509;
	float fRec236[2];
	FAUSTFLOAT fVbargraph3;
	float fConst510;
	float fConst511;
	float fConst512;
	float fConst513;
	float fConst514;
	float fConst515;
	float fConst516;
	float fConst517;
	float fConst518;
	float fRec243[3];
	float fConst520;
	float fConst521;
	float fRec242[3];
	float fConst523;
	float fConst524;
	float fRec241[3];
	float fConst526;
	float fConst527;
	float fRec240[2];
	FAUSTFLOAT fVbargraph4;
	float fConst528;
	float fConst529;
	float fConst530;
	float fConst531;
	float fConst532;
	float fConst533;
	float fConst534;
	float fConst535;
	float fConst536;
	float fRec247[3];
	float fConst538;
	float fConst539;
	float fRec246[3];
	float fConst541;
	float fConst542;
	float fRec245[3];
	float fConst544;
	float fConst545;
	float fRec244[2];
	FAUSTFLOAT fVbargraph5;
	float fConst546;
	float fConst547;
	float fConst548;
	float fConst549;
	float fConst550;
	float fConst551;
	float fConst552;
	float fConst553;
	float fConst554;
	float fRec251[3];
	float fConst556;
	float fConst557;
	float fRec250[3];
	float fConst559;
	float fConst560;
	float fRec249[3];
	float fConst562;
	float fConst563;
	float fRec248[2];
	FAUSTFLOAT fVbargraph6;
	float fConst564;
	float fConst565;
	float fConst566;
	float fConst567;
	float fConst568;
	float fConst569;
	float fConst570;
	float fConst571;
	float fConst572;
	float fRec255[3];
	float fConst574;
	float fConst575;
	float fRec254[3];
	float fConst577;
	float fConst578;
	float fRec253[3];
	float fConst580;
	float fConst581;
	float fRec252[2];
	FAUSTFLOAT fVbargraph7;
	float fConst582;
	float fConst583;
	float fConst584;
	float fConst585;
	float fConst586;
	float fConst587;
	float fConst588;
	float fConst589;
	float fConst590;
	float fRec259[3];
	float fConst592;
	float fConst593;
	float fRec258[3];
	float fConst595;
	float fConst596;
	float fRec257[3];
	float fConst598;
	float fConst599;
	float fRec256[2];
	FAUSTFLOAT fVbargraph8;
	float fConst600;
	float fConst601;
	float fConst602;
	float fConst603;
	float fConst604;
	float fConst605;
	float fConst606;
	float fConst607;
	float fConst608;
	float fRec263[3];
	float fConst610;
	float fConst611;
	float fRec262[3];
	float fConst613;
	float fConst614;
	float fRec261[3];
	float fConst616;
	float fConst617;
	float fRec260[2];
	FAUSTFLOAT fVbargraph9;
	float fConst618;
	float fConst619;
	float fConst620;
	float fConst621;
	float fConst622;
	float fConst623;
	float fConst624;
	float fConst625;
	float fConst626;
	float fRec267[3];
	float fConst628;
	float fConst629;
	float fRec266[3];
	float fConst631;
	float fConst632;
	float fRec265[3];
	float fConst634;
	float fConst635;
	float fRec264[2];
	FAUSTFLOAT fVbargraph10;
	float fConst636;
	float fConst637;
	float fConst638;
	float fConst639;
	float fConst640;
	float fConst641;
	float fConst642;
	float fConst643;
	float fConst644;
	float fRec271[3];
	float fConst646;
	float fConst647;
	float fRec270[3];
	float fConst649;
	float fConst650;
	float fRec269[3];
	float fConst652;
	float fConst653;
	float fRec268[2];
	FAUSTFLOAT fVbargraph11;
	float fConst654;
	float fConst655;
	float fConst656;
	float fConst657;
	float fConst658;
	float fConst659;
	float fConst660;
	float fConst661;
	float fConst662;
	float fRec275[3];
	float fConst664;
	float fConst665;
	float fRec274[3];
	float fConst667;
	float fConst668;
	float fRec273[3];
	float fConst670;
	float fConst671;
	float fRec272[2];
	FAUSTFLOAT fVbargraph12;
	float fConst672;
	float fConst673;
	float fConst674;
	float fConst675;
	float fConst676;
	float fConst677;
	float fConst678;
	float fConst679;
	float fConst680;
	float fRec279[3];
	float fConst682;
	float fConst683;
	float fRec278[3];
	float fConst685;
	float fConst686;
	float fRec277[3];
	float fConst688;
	float fConst689;
	float fRec276[2];
	FAUSTFLOAT fVbargraph13;
	float fConst690;
	float fConst691;
	float fConst692;
	float fConst693;
	float fConst694;
	float fConst695;
	float fConst696;
	float fConst697;
	float fConst698;
	float fRec283[3];
	float fConst700;
	float fConst701;
	float fRec282[3];
	float fConst703;
	float fConst704;
	float fRec281[3];
	float fConst706;
	float fConst707;
	float fRec280[2];
	FAUSTFLOAT fVbargraph14;
	float fConst708;
	float fConst709;
	float fConst710;
	float fConst711;
	float fConst712;
	float fConst713;
	float fConst714;
	float fConst715;
	float fConst716;
	float fRec287[3];
	float fConst718;
	float fConst719;
	float fRec286[3];
	float fConst721;
	float fConst722;
	float fRec285[3];
	float fConst724;
	float fConst725;
	float fRec284[2];
	FAUSTFLOAT fVbargraph15;
	float fConst726;
	float fConst727;
	float fConst728;
	float fConst729;
	float fConst730;
	float fConst731;
	float fConst732;
	float fConst733;
	float fConst734;
	float fRec291[3];
	float fConst736;
	float fConst737;
	float fRec290[3];
	float fConst739;
	float fConst740;
	float fRec289[3];
	float fConst742;
	float fConst743;
	float fRec288[2];
	FAUSTFLOAT fVbargraph16;
	float fConst744;
	float fConst745;
	float fConst746;
	float fConst747;
	float fConst748;
	float fConst749;
	float fConst750;
	float fConst751;
	float fConst752;
	float fRec295[3];
	float fConst754;
	float fConst755;
	float fRec294[3];
	float fConst757;
	float fConst758;
	float fRec293[3];
	float fConst760;
	float fConst761;
	float fRec292[2];
	FAUSTFLOAT fVbargraph17;
	float fConst762;
	float fConst763;
	float fConst764;
	float fConst765;
	float fConst766;
	float fConst767;
	float fConst768;
	float fConst769;
	float fConst770;
	float fRec299[3];
	float fConst772;
	float fConst773;
	float fRec298[3];
	float fConst775;
	float fConst776;
	float fRec297[3];
	float fConst778;
	float fConst779;
	float fRec296[2];
	FAUSTFLOAT fVbargraph18;
	FAUSTFLOAT fHslider336;
	float fRec300[2];
	
 public:
	
	void metadata(Meta* m) { 
		m->declare("aanl.lib/name", "Faust Antialiased Nonlinearities");
		m->declare("aanl.lib/version", "0.3");
		m->declare("analyzers.lib/amp_follower_ar:author", "Jonatan Liljedahl, revised by Romain Michon");
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "0.2");
		m->declare("author", "Motaz + Codex");
		m->declare("basics.lib/listInterp:author", "Romain Michon");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/sAndH:author", "Romain Michon");
		m->declare("basics.lib/version", "0.9");
		m->declare("compile_options", "-a /usr/share/faust/bench.cpp -lang cpp -i -es 1 -mcd 16 -single -ftz 0");
		m->declare("compressors.lib/compression_gain_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compression_gain_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compression_gain_mono:license", "MIT-style STK-4.3 license");
		m->declare("compressors.lib/compressor_lad_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compressor_lad_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compressor_lad_mono:license", "MIT-style STK-4.3 license");
		m->declare("compressors.lib/compressor_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/compressor_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/compressor_mono:license", "MIT-style STK-4.3 license");
		m->declare("compressors.lib/limiter_1176_R4_mono:author", "Julius O. Smith III");
		m->declare("compressors.lib/limiter_1176_R4_mono:copyright", "Copyright (C) 2014-2020 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("compressors.lib/limiter_1176_R4_mono:license", "MIT-style STK-4.3 license");
		m->declare("compressors.lib/name", "Faust Compressor Effect Library");
		m->declare("compressors.lib/version", "0.4");
		m->declare("filename", "bazz-main.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/dcblocker:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblocker:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblocker:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/highpass6e:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass6e:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass6e:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass6e:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass6e:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass6e:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/nlf2:author", "Julius O. Smith III");
		m->declare("filters.lib/nlf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/nlf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/resonbp:author", "Julius O. Smith III");
		m->declare("filters.lib/resonbp:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/resonbp:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "0.3");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "MIT-style STK-4.3 license");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.5");
		m->declare("name", "bazz- v1");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "0.4");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/saw2ptr:author", "Julius O. Smith III");
		m->declare("oscillators.lib/saw2ptr:license", "STK-4.3");
		m->declare("oscillators.lib/version", "0.3");
		m->declare("physmodels.lib/SFFormantModel:author", "Mike Olsen");
		m->declare("physmodels.lib/autobendFreq:author", "Mike Olsen");
		m->declare("physmodels.lib/formantFilterbank:author", "Mike Olsen");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "0.1");
		m->declare("physmodels.lib/vocalEffort:author", "Mike Olsen");
		m->declare("physmodels.lib/voiceGender:author", "Mike Olsen");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "0.3");
		m->declare("signals.lib/name", "Faust Signal Routing Library");
		m->declare("signals.lib/onePoleSwitching:author", "Jonatan Liljedahl, revised by Dario Sanfilippo");
		m->declare("signals.lib/onePoleSwitching:licence", "STK-4.3");
		m->declare("signals.lib/version", "0.3");
		m->declare("version", "1.0");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
		mydspSIG0* sig0 = newmydspSIG0();
		sig0->instanceInitmydspSIG0(sample_rate);
		sig0->fillmydspSIG0(65536, ftbl0mydspSIG0);
		deletemydspSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, float(fSampleRate)));
		fConst1 = 44.1f / fConst0;
		fConst2 = 1.0f - fConst1;
		fConst3 = 0.004166667f / fConst0;
		fConst4 = 1.0f / fConst0;
		float fConst5 = std::tan(618.4623f / fConst0);
		float fConst6 = mydsp_faustpower2_f(fConst5);
		float fConst7 = 1.0f / fConst6;
		fConst8 = 2.0f * (1.0693583f - fConst7);
		float fConst9 = 1.0f / fConst5;
		fConst10 = (fConst9 + -0.16840488f) / fConst5 + 1.0693583f;
		fConst11 = 1.0f / ((fConst9 + 0.16840488f) / fConst5 + 1.0693583f);
		fConst12 = 2.0f * (0.6896214f - fConst7);
		fConst13 = (fConst9 + -0.51247865f) / fConst5 + 0.6896214f;
		fConst14 = 1.0f / ((fConst9 + 0.51247865f) / fConst5 + 0.6896214f);
		fConst15 = 2.0f * (0.2452915f - fConst7);
		fConst16 = (fConst9 + -0.78241307f) / fConst5 + 0.2452915f;
		fConst17 = 1.0f / ((fConst9 + 0.78241307f) / fConst5 + 0.2452915f);
		float fConst18 = std::tan(779.2137f / fConst0);
		float fConst19 = mydsp_faustpower2_f(fConst18);
		float fConst20 = 1.0f / fConst19;
		fConst21 = 2.0f * (1.0693583f - fConst20);
		float fConst22 = 1.0f / fConst18;
		fConst23 = (fConst22 + -0.16840488f) / fConst18 + 1.0693583f;
		fConst24 = 1.0f / ((fConst22 + 0.16840488f) / fConst18 + 1.0693583f);
		fConst25 = 2.0f * (0.6896214f - fConst20);
		fConst26 = (fConst22 + -0.51247865f) / fConst18 + 0.6896214f;
		fConst27 = 1.0f / ((fConst22 + 0.51247865f) / fConst18 + 0.6896214f);
		fConst28 = 2.0f * (0.2452915f - fConst20);
		fConst29 = (fConst22 + -0.78241307f) / fConst18 + 0.2452915f;
		fConst30 = 1.0f / ((fConst22 + 0.78241307f) / fConst18 + 0.2452915f);
		float fConst31 = std::tan(981.7477f / fConst0);
		float fConst32 = mydsp_faustpower2_f(fConst31);
		float fConst33 = 1.0f / fConst32;
		fConst34 = 2.0f * (1.0693583f - fConst33);
		float fConst35 = 1.0f / fConst31;
		fConst36 = (fConst35 + -0.16840488f) / fConst31 + 1.0693583f;
		fConst37 = 1.0f / ((fConst35 + 0.16840488f) / fConst31 + 1.0693583f);
		fConst38 = 2.0f * (0.6896214f - fConst33);
		fConst39 = (fConst35 + -0.51247865f) / fConst31 + 0.6896214f;
		fConst40 = 1.0f / ((fConst35 + 0.51247865f) / fConst31 + 0.6896214f);
		fConst41 = 2.0f * (0.2452915f - fConst33);
		fConst42 = (fConst35 + -0.78241307f) / fConst31 + 0.2452915f;
		fConst43 = 1.0f / ((fConst35 + 0.78241307f) / fConst31 + 0.2452915f);
		float fConst44 = std::tan(1236.9246f / fConst0);
		float fConst45 = mydsp_faustpower2_f(fConst44);
		float fConst46 = 1.0f / fConst45;
		fConst47 = 2.0f * (1.0693583f - fConst46);
		float fConst48 = 1.0f / fConst44;
		fConst49 = (fConst48 + -0.16840488f) / fConst44 + 1.0693583f;
		fConst50 = 1.0f / ((fConst48 + 0.16840488f) / fConst44 + 1.0693583f);
		fConst51 = 2.0f * (0.6896214f - fConst46);
		fConst52 = (fConst48 + -0.51247865f) / fConst44 + 0.6896214f;
		fConst53 = 1.0f / ((fConst48 + 0.51247865f) / fConst44 + 0.6896214f);
		fConst54 = 2.0f * (0.2452915f - fConst46);
		fConst55 = (fConst48 + -0.78241307f) / fConst44 + 0.2452915f;
		fConst56 = 1.0f / ((fConst48 + 0.78241307f) / fConst44 + 0.2452915f);
		float fConst57 = std::tan(1558.4274f / fConst0);
		float fConst58 = mydsp_faustpower2_f(fConst57);
		float fConst59 = 1.0f / fConst58;
		fConst60 = 2.0f * (1.0693583f - fConst59);
		float fConst61 = 1.0f / fConst57;
		fConst62 = (fConst61 + -0.16840488f) / fConst57 + 1.0693583f;
		fConst63 = 1.0f / ((fConst61 + 0.16840488f) / fConst57 + 1.0693583f);
		fConst64 = 2.0f * (0.6896214f - fConst59);
		fConst65 = (fConst61 + -0.51247865f) / fConst57 + 0.6896214f;
		fConst66 = 1.0f / ((fConst61 + 0.51247865f) / fConst57 + 0.6896214f);
		fConst67 = 2.0f * (0.2452915f - fConst59);
		fConst68 = (fConst61 + -0.78241307f) / fConst57 + 0.2452915f;
		fConst69 = 1.0f / ((fConst61 + 0.78241307f) / fConst57 + 0.2452915f);
		float fConst70 = std::tan(1963.4954f / fConst0);
		float fConst71 = mydsp_faustpower2_f(fConst70);
		float fConst72 = 1.0f / fConst71;
		fConst73 = 2.0f * (1.0693583f - fConst72);
		float fConst74 = 1.0f / fConst70;
		fConst75 = (fConst74 + -0.16840488f) / fConst70 + 1.0693583f;
		fConst76 = 1.0f / ((fConst74 + 0.16840488f) / fConst70 + 1.0693583f);
		fConst77 = 2.0f * (0.6896214f - fConst72);
		fConst78 = (fConst74 + -0.51247865f) / fConst70 + 0.6896214f;
		fConst79 = 1.0f / ((fConst74 + 0.51247865f) / fConst70 + 0.6896214f);
		fConst80 = 2.0f * (0.2452915f - fConst72);
		fConst81 = (fConst74 + -0.78241307f) / fConst70 + 0.2452915f;
		fConst82 = 1.0f / ((fConst74 + 0.78241307f) / fConst70 + 0.2452915f);
		float fConst83 = std::tan(2473.849f / fConst0);
		float fConst84 = mydsp_faustpower2_f(fConst83);
		float fConst85 = 1.0f / fConst84;
		fConst86 = 2.0f * (1.0693583f - fConst85);
		float fConst87 = 1.0f / fConst83;
		fConst88 = (fConst87 + -0.16840488f) / fConst83 + 1.0693583f;
		fConst89 = 1.0f / ((fConst87 + 0.16840488f) / fConst83 + 1.0693583f);
		fConst90 = 2.0f * (0.6896214f - fConst85);
		fConst91 = (fConst87 + -0.51247865f) / fConst83 + 0.6896214f;
		fConst92 = 1.0f / ((fConst87 + 0.51247865f) / fConst83 + 0.6896214f);
		fConst93 = 2.0f * (0.2452915f - fConst85);
		fConst94 = (fConst87 + -0.78241307f) / fConst83 + 0.2452915f;
		fConst95 = 1.0f / ((fConst87 + 0.78241307f) / fConst83 + 0.2452915f);
		float fConst96 = std::tan(3116.8547f / fConst0);
		float fConst97 = mydsp_faustpower2_f(fConst96);
		float fConst98 = 1.0f / fConst97;
		fConst99 = 2.0f * (1.0693583f - fConst98);
		float fConst100 = 1.0f / fConst96;
		fConst101 = (fConst100 + -0.16840488f) / fConst96 + 1.0693583f;
		fConst102 = 1.0f / ((fConst100 + 0.16840488f) / fConst96 + 1.0693583f);
		fConst103 = 2.0f * (0.6896214f - fConst98);
		fConst104 = (fConst100 + -0.51247865f) / fConst96 + 0.6896214f;
		fConst105 = 1.0f / ((fConst100 + 0.51247865f) / fConst96 + 0.6896214f);
		fConst106 = 2.0f * (0.2452915f - fConst98);
		fConst107 = (fConst100 + -0.78241307f) / fConst96 + 0.2452915f;
		fConst108 = 1.0f / ((fConst100 + 0.78241307f) / fConst96 + 0.2452915f);
		float fConst109 = std::tan(3926.9907f / fConst0);
		float fConst110 = mydsp_faustpower2_f(fConst109);
		float fConst111 = 1.0f / fConst110;
		fConst112 = 2.0f * (1.0693583f - fConst111);
		float fConst113 = 1.0f / fConst109;
		fConst114 = (fConst113 + -0.16840488f) / fConst109 + 1.0693583f;
		fConst115 = 1.0f / ((fConst113 + 0.16840488f) / fConst109 + 1.0693583f);
		fConst116 = 2.0f * (0.6896214f - fConst111);
		fConst117 = (fConst113 + -0.51247865f) / fConst109 + 0.6896214f;
		fConst118 = 1.0f / ((fConst113 + 0.51247865f) / fConst109 + 0.6896214f);
		fConst119 = 2.0f * (0.2452915f - fConst111);
		fConst120 = (fConst113 + -0.78241307f) / fConst109 + 0.2452915f;
		fConst121 = 1.0f / ((fConst113 + 0.78241307f) / fConst109 + 0.2452915f);
		float fConst122 = std::tan(4947.698f / fConst0);
		float fConst123 = mydsp_faustpower2_f(fConst122);
		float fConst124 = 1.0f / fConst123;
		fConst125 = 2.0f * (1.0693583f - fConst124);
		float fConst126 = 1.0f / fConst122;
		fConst127 = (fConst126 + -0.16840488f) / fConst122 + 1.0693583f;
		fConst128 = 1.0f / ((fConst126 + 0.16840488f) / fConst122 + 1.0693583f);
		fConst129 = 2.0f * (0.6896214f - fConst124);
		fConst130 = (fConst126 + -0.51247865f) / fConst122 + 0.6896214f;
		fConst131 = 1.0f / ((fConst126 + 0.51247865f) / fConst122 + 0.6896214f);
		fConst132 = 2.0f * (0.2452915f - fConst124);
		fConst133 = (fConst126 + -0.78241307f) / fConst122 + 0.2452915f;
		fConst134 = 1.0f / ((fConst126 + 0.78241307f) / fConst122 + 0.2452915f);
		float fConst135 = std::tan(6233.7095f / fConst0);
		float fConst136 = mydsp_faustpower2_f(fConst135);
		float fConst137 = 1.0f / fConst136;
		fConst138 = 2.0f * (1.0693583f - fConst137);
		float fConst139 = 1.0f / fConst135;
		fConst140 = (fConst139 + -0.16840488f) / fConst135 + 1.0693583f;
		fConst141 = 1.0f / ((fConst139 + 0.16840488f) / fConst135 + 1.0693583f);
		fConst142 = 2.0f * (0.6896214f - fConst137);
		fConst143 = (fConst139 + -0.51247865f) / fConst135 + 0.6896214f;
		fConst144 = 1.0f / ((fConst139 + 0.51247865f) / fConst135 + 0.6896214f);
		fConst145 = 2.0f * (0.2452915f - fConst137);
		fConst146 = (fConst139 + -0.78241307f) / fConst135 + 0.2452915f;
		fConst147 = 1.0f / ((fConst139 + 0.78241307f) / fConst135 + 0.2452915f);
		float fConst148 = std::tan(7853.9814f / fConst0);
		float fConst149 = mydsp_faustpower2_f(fConst148);
		float fConst150 = 1.0f / fConst149;
		fConst151 = 2.0f * (1.0693583f - fConst150);
		float fConst152 = 1.0f / fConst148;
		fConst153 = (fConst152 + -0.16840488f) / fConst148 + 1.0693583f;
		fConst154 = 1.0f / ((fConst152 + 0.16840488f) / fConst148 + 1.0693583f);
		fConst155 = 2.0f * (0.6896214f - fConst150);
		fConst156 = (fConst152 + -0.51247865f) / fConst148 + 0.6896214f;
		fConst157 = 1.0f / ((fConst152 + 0.51247865f) / fConst148 + 0.6896214f);
		fConst158 = 2.0f * (0.2452915f - fConst150);
		fConst159 = (fConst152 + -0.78241307f) / fConst148 + 0.2452915f;
		fConst160 = 1.0f / ((fConst152 + 0.78241307f) / fConst148 + 0.2452915f);
		float fConst161 = std::tan(9895.396f / fConst0);
		float fConst162 = mydsp_faustpower2_f(fConst161);
		float fConst163 = 1.0f / fConst162;
		fConst164 = 2.0f * (1.0693583f - fConst163);
		float fConst165 = 1.0f / fConst161;
		fConst166 = (fConst165 + -0.16840488f) / fConst161 + 1.0693583f;
		fConst167 = 1.0f / ((fConst165 + 0.16840488f) / fConst161 + 1.0693583f);
		fConst168 = 2.0f * (0.6896214f - fConst163);
		fConst169 = (fConst165 + -0.51247865f) / fConst161 + 0.6896214f;
		fConst170 = 1.0f / ((fConst165 + 0.51247865f) / fConst161 + 0.6896214f);
		fConst171 = 2.0f * (0.2452915f - fConst163);
		fConst172 = (fConst165 + -0.78241307f) / fConst161 + 0.2452915f;
		fConst173 = 1.0f / ((fConst165 + 0.78241307f) / fConst161 + 0.2452915f);
		float fConst174 = std::tan(12467.419f / fConst0);
		float fConst175 = mydsp_faustpower2_f(fConst174);
		float fConst176 = 1.0f / fConst175;
		fConst177 = 2.0f * (1.0693583f - fConst176);
		float fConst178 = 1.0f / fConst174;
		fConst179 = (fConst178 + -0.16840488f) / fConst174 + 1.0693583f;
		fConst180 = 1.0f / ((fConst178 + 0.16840488f) / fConst174 + 1.0693583f);
		fConst181 = 2.0f * (0.6896214f - fConst176);
		fConst182 = (fConst178 + -0.51247865f) / fConst174 + 0.6896214f;
		fConst183 = 1.0f / ((fConst178 + 0.51247865f) / fConst174 + 0.6896214f);
		fConst184 = 2.0f * (0.2452915f - fConst176);
		fConst185 = (fConst178 + -0.78241307f) / fConst174 + 0.2452915f;
		fConst186 = 1.0f / ((fConst178 + 0.78241307f) / fConst174 + 0.2452915f);
		float fConst187 = std::tan(15707.963f / fConst0);
		float fConst188 = mydsp_faustpower2_f(fConst187);
		float fConst189 = 1.0f / fConst188;
		fConst190 = 2.0f * (1.0693583f - fConst189);
		float fConst191 = 1.0f / fConst187;
		fConst192 = (fConst191 + -0.16840488f) / fConst187 + 1.0693583f;
		fConst193 = 1.0f / ((fConst191 + 0.16840488f) / fConst187 + 1.0693583f);
		fConst194 = 2.0f * (0.6896214f - fConst189);
		fConst195 = (fConst191 + -0.51247865f) / fConst187 + 0.6896214f;
		fConst196 = 1.0f / ((fConst191 + 0.51247865f) / fConst187 + 0.6896214f);
		fConst197 = 2.0f * (0.2452915f - fConst189);
		fConst198 = (fConst191 + -0.78241307f) / fConst187 + 0.2452915f;
		fConst199 = 1.0f / ((fConst191 + 0.78241307f) / fConst187 + 0.2452915f);
		float fConst200 = std::tan(19790.793f / fConst0);
		float fConst201 = mydsp_faustpower2_f(fConst200);
		float fConst202 = 1.0f / fConst201;
		fConst203 = 2.0f * (1.0693583f - fConst202);
		float fConst204 = 1.0f / fConst200;
		fConst205 = (fConst204 + -0.16840488f) / fConst200 + 1.0693583f;
		fConst206 = 1.0f / ((fConst204 + 0.16840488f) / fConst200 + 1.0693583f);
		fConst207 = 2.0f * (0.6896214f - fConst202);
		fConst208 = (fConst204 + -0.51247865f) / fConst200 + 0.6896214f;
		fConst209 = 1.0f / ((fConst204 + 0.51247865f) / fConst200 + 0.6896214f);
		fConst210 = 2.0f * (0.2452915f - fConst202);
		fConst211 = (fConst204 + -0.78241307f) / fConst200 + 0.2452915f;
		fConst212 = 1.0f / ((fConst204 + 0.78241307f) / fConst200 + 0.2452915f);
		float fConst213 = std::tan(24934.838f / fConst0);
		float fConst214 = mydsp_faustpower2_f(fConst213);
		float fConst215 = 1.0f / fConst214;
		fConst216 = 2.0f * (1.0693583f - fConst215);
		float fConst217 = 1.0f / fConst213;
		fConst218 = (fConst217 + -0.16840488f) / fConst213 + 1.0693583f;
		fConst219 = 1.0f / ((fConst217 + 0.16840488f) / fConst213 + 1.0693583f);
		fConst220 = 2.0f * (0.6896214f - fConst215);
		fConst221 = (fConst217 + -0.51247865f) / fConst213 + 0.6896214f;
		fConst222 = 1.0f / ((fConst217 + 0.51247865f) / fConst213 + 0.6896214f);
		fConst223 = 2.0f * (0.2452915f - fConst215);
		fConst224 = (fConst217 + -0.78241307f) / fConst213 + 0.2452915f;
		fConst225 = 1.0f / ((fConst217 + 0.78241307f) / fConst213 + 0.2452915f);
		float fConst226 = std::tan(31415.926f / fConst0);
		float fConst227 = mydsp_faustpower2_f(fConst226);
		float fConst228 = 1.0f / fConst227;
		fConst229 = 2.0f * (1.0693583f - fConst228);
		float fConst230 = 1.0f / fConst226;
		fConst231 = (fConst230 + -0.16840488f) / fConst226 + 1.0693583f;
		fConst232 = 1.0f / ((fConst230 + 0.16840488f) / fConst226 + 1.0693583f);
		fConst233 = 2.0f * (0.6896214f - fConst228);
		fConst234 = (fConst230 + -0.51247865f) / fConst226 + 0.6896214f;
		fConst235 = 1.0f / ((fConst230 + 0.51247865f) / fConst226 + 0.6896214f);
		fConst236 = 2.0f * (0.2452915f - fConst228);
		fConst237 = (fConst230 + -0.78241307f) / fConst226 + 0.2452915f;
		fConst238 = 1.0f / ((fConst230 + 0.78241307f) / fConst226 + 0.2452915f);
		fConst239 = std::exp(0.0f - 2.5e+03f / fConst0);
		fConst240 = 3.1415927f / fConst0;
		fConst241 = 0.8f / fConst0;
		fConst242 = 0.001f * fConst0;
		float fConst243 = 3141.5928f / fConst0;
		fConst244 = std::cos(fConst243);
		fConst245 = std::sin(fConst243);
		float fConst246 = 1.0f / std::tan(1570.7964f / fConst0);
		fConst247 = 1.0f - fConst246;
		fConst248 = 1.0f / (fConst246 + 1.0f);
		fConst249 = std::exp(0.0f - 1.0f / std::max<float>(1.0f, 0.012f * fConst0));
		float fConst250 = std::tan(25132.742f / fConst0);
		float fConst251 = mydsp_faustpower2_f(fConst250);
		fConst252 = 1.0f / fConst251;
		fConst253 = 2.0f * (1.0f - fConst252);
		float fConst254 = 1.0f / fConst250;
		fConst255 = (fConst254 + -1.4142135f) / fConst250 + 1.0f;
		float fConst256 = (fConst254 + 1.4142135f) / fConst250 + 1.0f;
		fConst257 = 1.0f / fConst256;
		float fConst258 = std::tan(41547.562f / fConst0);
		float fConst259 = mydsp_faustpower2_f(fConst0);
		float fConst260 = std::sqrt(4.0f * fConst259 * std::tan(36128.316f / fConst0) * fConst258);
		float fConst261 = mydsp_faustpower2_f(fConst260);
		float fConst262 = mydsp_faustpower3_f(fConst4);
		float fConst263 = fConst262 * fConst261;
		float fConst264 = 11.313708f / fConst0;
		float fConst265 = fConst264 + 2.828427f * fConst263;
		float fConst266 = fConst0 * fConst258;
		float fConst267 = 2.0f * fConst266 - 0.5f * (fConst261 / fConst266);
		float fConst268 = mydsp_faustpower2_f(fConst267);
		fConst269 = 4.0f * fConst268;
		float fConst270 = mydsp_faustpower2_f(fConst4);
		float fConst271 = mydsp_faustpower4_f(fConst4);
		float fConst272 = fConst271 * mydsp_faustpower4_f(fConst260);
		float fConst273 = fConst272 + fConst270 * (fConst269 + 8.0f * fConst261);
		fConst274 = fConst273 + fConst267 * (0.0f - fConst265) + 16.0f;
		float fConst275 = 5.656854f * fConst263;
		float fConst276 = 22.627417f / fConst0;
		float fConst277 = 4.0f * fConst272;
		fConst278 = fConst277 + fConst267 * (fConst276 - fConst275) + -64.0f;
		float fConst279 = 8.0f * fConst268;
		fConst280 = 6.0f * fConst272 + fConst270 * (0.0f - (fConst279 + 16.0f * fConst261)) + 96.0f;
		fConst281 = fConst277 + fConst267 * (fConst275 - fConst276) + -64.0f;
		fConst282 = 1.0f / (fConst267 * fConst265 + fConst273 + 16.0f);
		fConst283 = 11234.0f / fConst0;
		fConst284 = 9676.0f / fConst0;
		fConst285 = 7913.0f / fConst0;
		fConst286 = 6642.0f / fConst0;
		fConst287 = 5494.0f / fConst0;
		fConst288 = 4.1e+03f / fConst0;
		fConst289 = 0.0f - fConst279;
		float fConst290 = std::tan(33363.715f / fConst0);
		float fConst291 = std::sqrt(4.0f * fConst259 * std::tan(28274.334f / fConst0) * fConst290);
		float fConst292 = mydsp_faustpower2_f(fConst291);
		float fConst293 = fConst262 * fConst292;
		float fConst294 = fConst264 + 2.828427f * fConst293;
		float fConst295 = fConst0 * fConst290;
		float fConst296 = 2.0f * fConst295 - 0.5f * (fConst292 / fConst295);
		float fConst297 = mydsp_faustpower2_f(fConst296);
		fConst298 = 4.0f * fConst297;
		float fConst299 = fConst271 * mydsp_faustpower4_f(fConst291);
		float fConst300 = fConst299 + fConst270 * (fConst298 + 8.0f * fConst292);
		fConst301 = fConst300 + fConst296 * (0.0f - fConst294) + 16.0f;
		float fConst302 = 5.656854f * fConst293;
		float fConst303 = 4.0f * fConst299;
		fConst304 = fConst303 + fConst296 * (fConst276 - fConst302) + -64.0f;
		float fConst305 = 8.0f * fConst297;
		fConst306 = 6.0f * fConst299 + fConst270 * (0.0f - (fConst305 + 16.0f * fConst292)) + 96.0f;
		fConst307 = fConst303 + fConst296 * (fConst302 - fConst276) + -64.0f;
		fConst308 = 1.0f / (fConst296 * fConst294 + fConst300 + 16.0f);
		fConst309 = 0.0f - fConst305;
		fConst310 = 0.45f * fConst270;
		fConst311 = std::exp(0.0f - 1.0f / std::max<float>(1.0f, 0.015f * fConst0));
		fConst312 = 0.0f - 2.0f / fConst251;
		fConst313 = 2.2f / fConst256;
		fConst314 = 2.0f * (1.0f - fConst228);
		fConst315 = (fConst230 + -1.4142135f) / fConst226 + 1.0f;
		fConst316 = 1.0f / ((fConst230 + 1.4142135f) / fConst226 + 1.0f);
		float fConst317 = std::tan(5654.8667f / fConst0);
		float fConst318 = mydsp_faustpower2_f(fConst317);
		fConst319 = 1.0f / fConst318;
		fConst320 = 2.0f * (1.0f - fConst319);
		float fConst321 = 1.0f / fConst317;
		fConst322 = (fConst321 + -1.4142135f) / fConst317 + 1.0f;
		fConst323 = 1.0f / ((fConst321 + 1.4142135f) / fConst317 + 1.0f);
		fConst324 = std::exp(0.0f - 1.0f / std::max<float>(1.0f, 0.007f * fConst0));
		fConst325 = 0.0f - 2.0f / fConst318;
		fConst326 = std::exp(0.0f - 1.0f / std::max<float>(1.0f, 0.0006f * fConst0));
		fConst327 = std::exp(0.0f - 2.0f / fConst0);
		fConst328 = std::exp(0.0f - 1.25e+03f / fConst0);
		fConst329 = 1.0f - fConst239;
		float fConst330 = 0.0001f / fConst227;
		fConst331 = fConst330 + 0.0004332272f;
		fConst332 = 2.0f * (0.0004332272f - fConst330);
		fConst333 = fConst228 + 7.6217313f;
		fConst334 = 2.0f * (7.6217313f - fConst228);
		fConst335 = fConst228 + 53.53615f;
		fConst336 = 2.0f * (53.53615f - fConst228);
		float fConst337 = 0.0001f / fConst214;
		fConst338 = fConst337 + 0.0004332272f;
		fConst339 = 2.0f * (0.0004332272f - fConst337);
		fConst340 = fConst215 + 7.6217313f;
		fConst341 = 2.0f * (7.6217313f - fConst215);
		fConst342 = fConst215 + 53.53615f;
		fConst343 = 2.0f * (53.53615f - fConst215);
		float fConst344 = 0.0001f / fConst201;
		fConst345 = fConst344 + 0.0004332272f;
		fConst346 = 2.0f * (0.0004332272f - fConst344);
		fConst347 = fConst202 + 7.6217313f;
		fConst348 = 2.0f * (7.6217313f - fConst202);
		fConst349 = fConst202 + 53.53615f;
		fConst350 = 2.0f * (53.53615f - fConst202);
		float fConst351 = 0.0001f / fConst188;
		fConst352 = fConst351 + 0.0004332272f;
		fConst353 = 2.0f * (0.0004332272f - fConst351);
		fConst354 = fConst189 + 7.6217313f;
		fConst355 = 2.0f * (7.6217313f - fConst189);
		fConst356 = fConst189 + 53.53615f;
		fConst357 = 2.0f * (53.53615f - fConst189);
		float fConst358 = 0.0001f / fConst175;
		fConst359 = fConst358 + 0.0004332272f;
		fConst360 = 2.0f * (0.0004332272f - fConst358);
		fConst361 = fConst176 + 7.6217313f;
		fConst362 = 2.0f * (7.6217313f - fConst176);
		fConst363 = fConst176 + 53.53615f;
		fConst364 = 2.0f * (53.53615f - fConst176);
		float fConst365 = 0.0001f / fConst162;
		fConst366 = fConst365 + 0.0004332272f;
		fConst367 = 2.0f * (0.0004332272f - fConst365);
		fConst368 = fConst163 + 7.6217313f;
		fConst369 = 2.0f * (7.6217313f - fConst163);
		fConst370 = fConst163 + 53.53615f;
		fConst371 = 2.0f * (53.53615f - fConst163);
		float fConst372 = 0.0001f / fConst149;
		fConst373 = fConst372 + 0.0004332272f;
		fConst374 = 2.0f * (0.0004332272f - fConst372);
		fConst375 = fConst150 + 7.6217313f;
		fConst376 = 2.0f * (7.6217313f - fConst150);
		fConst377 = fConst150 + 53.53615f;
		fConst378 = 2.0f * (53.53615f - fConst150);
		float fConst379 = 0.0001f / fConst136;
		fConst380 = fConst379 + 0.0004332272f;
		fConst381 = 2.0f * (0.0004332272f - fConst379);
		fConst382 = fConst137 + 7.6217313f;
		fConst383 = 2.0f * (7.6217313f - fConst137);
		fConst384 = fConst137 + 53.53615f;
		fConst385 = 2.0f * (53.53615f - fConst137);
		float fConst386 = 0.0001f / fConst123;
		fConst387 = fConst386 + 0.0004332272f;
		fConst388 = 2.0f * (0.0004332272f - fConst386);
		fConst389 = fConst124 + 7.6217313f;
		fConst390 = 2.0f * (7.6217313f - fConst124);
		fConst391 = fConst124 + 53.53615f;
		fConst392 = 2.0f * (53.53615f - fConst124);
		float fConst393 = 0.0001f / fConst110;
		fConst394 = fConst393 + 0.0004332272f;
		fConst395 = 2.0f * (0.0004332272f - fConst393);
		fConst396 = fConst111 + 7.6217313f;
		fConst397 = 2.0f * (7.6217313f - fConst111);
		fConst398 = fConst111 + 53.53615f;
		fConst399 = 2.0f * (53.53615f - fConst111);
		float fConst400 = 0.0001f / fConst97;
		fConst401 = fConst400 + 0.0004332272f;
		fConst402 = 2.0f * (0.0004332272f - fConst400);
		fConst403 = fConst98 + 7.6217313f;
		fConst404 = 2.0f * (7.6217313f - fConst98);
		fConst405 = fConst98 + 53.53615f;
		fConst406 = 2.0f * (53.53615f - fConst98);
		float fConst407 = 0.0001f / fConst84;
		fConst408 = fConst407 + 0.0004332272f;
		fConst409 = 2.0f * (0.0004332272f - fConst407);
		fConst410 = fConst85 + 7.6217313f;
		fConst411 = 2.0f * (7.6217313f - fConst85);
		fConst412 = fConst85 + 53.53615f;
		fConst413 = 2.0f * (53.53615f - fConst85);
		float fConst414 = 0.0001f / fConst71;
		fConst415 = fConst414 + 0.0004332272f;
		fConst416 = 2.0f * (0.0004332272f - fConst414);
		fConst417 = fConst72 + 7.6217313f;
		fConst418 = 2.0f * (7.6217313f - fConst72);
		fConst419 = fConst72 + 53.53615f;
		fConst420 = 2.0f * (53.53615f - fConst72);
		float fConst421 = 0.0001f / fConst58;
		fConst422 = fConst421 + 0.0004332272f;
		fConst423 = 2.0f * (0.0004332272f - fConst421);
		fConst424 = fConst59 + 7.6217313f;
		fConst425 = 2.0f * (7.6217313f - fConst59);
		fConst426 = fConst59 + 53.53615f;
		fConst427 = 2.0f * (53.53615f - fConst59);
		float fConst428 = 0.0001f / fConst45;
		fConst429 = fConst428 + 0.0004332272f;
		fConst430 = 2.0f * (0.0004332272f - fConst428);
		fConst431 = fConst46 + 7.6217313f;
		fConst432 = 2.0f * (7.6217313f - fConst46);
		fConst433 = fConst46 + 53.53615f;
		fConst434 = 2.0f * (53.53615f - fConst46);
		float fConst435 = 0.0001f / fConst32;
		fConst436 = fConst435 + 0.0004332272f;
		fConst437 = 2.0f * (0.0004332272f - fConst435);
		fConst438 = fConst33 + 7.6217313f;
		fConst439 = 2.0f * (7.6217313f - fConst33);
		fConst440 = fConst33 + 53.53615f;
		fConst441 = 2.0f * (53.53615f - fConst33);
		float fConst442 = 0.0001f / fConst19;
		fConst443 = fConst442 + 0.0004332272f;
		fConst444 = 2.0f * (0.0004332272f - fConst442);
		fConst445 = fConst20 + 7.6217313f;
		fConst446 = 2.0f * (7.6217313f - fConst20);
		fConst447 = fConst20 + 53.53615f;
		fConst448 = 2.0f * (53.53615f - fConst20);
		float fConst449 = 0.0001f / fConst6;
		fConst450 = fConst449 + 0.0004332272f;
		fConst451 = 2.0f * (0.0004332272f - fConst449);
		fConst452 = fConst7 + 7.6217313f;
		fConst453 = 2.0f * (7.6217313f - fConst7);
		fConst454 = fConst7 + 53.53615f;
		fConst455 = 2.0f * (53.53615f - fConst7);
		fConst456 = 2.0f * (0.9351402f - fConst7);
		fConst457 = (fConst9 + -0.15748216f) / fConst5 + 0.9351402f;
		fConst458 = 1.0f / ((fConst9 + 0.15748216f) / fConst5 + 0.9351402f);
		fConst459 = 2.0f * (1.4500711f - fConst7);
		fConst460 = (fConst9 + -0.74313045f) / fConst5 + 1.4500711f;
		fConst461 = 1.0f / ((fConst9 + 0.74313045f) / fConst5 + 1.4500711f);
		fConst462 = 2.0f * (4.0767817f - fConst7);
		fConst463 = (fConst9 + -3.1897273f) / fConst5 + 4.0767817f;
		fConst464 = 1.0f / ((fConst9 + 3.1897273f) / fConst5 + 4.0767817f);
		float fConst465 = 0.0017661728f / fConst6;
		fConst466 = fConst465 + 0.0004076782f;
		fConst467 = 2.0f * (0.0004076782f - fConst465);
		float fConst468 = 11.0520525f / fConst6;
		fConst469 = fConst468 + 1.4500711f;
		fConst470 = 2.0f * (1.4500711f - fConst468);
		float fConst471 = 50.06381f / fConst6;
		fConst472 = fConst471 + 0.9351402f;
		fConst473 = 2.0f * (0.9351402f - fConst471);
		fConst474 = 2.0f * (0.9351402f - fConst20);
		fConst475 = (fConst22 + -0.15748216f) / fConst18 + 0.9351402f;
		fConst476 = 1.0f / ((fConst22 + 0.15748216f) / fConst18 + 0.9351402f);
		fConst477 = 2.0f * (1.4500711f - fConst20);
		fConst478 = (fConst22 + -0.74313045f) / fConst18 + 1.4500711f;
		fConst479 = 1.0f / ((fConst22 + 0.74313045f) / fConst18 + 1.4500711f);
		fConst480 = 2.0f * (4.0767817f - fConst20);
		fConst481 = (fConst22 + -3.1897273f) / fConst18 + 4.0767817f;
		fConst482 = 1.0f / ((fConst22 + 3.1897273f) / fConst18 + 4.0767817f);
		float fConst483 = 0.0017661728f / fConst19;
		fConst484 = fConst483 + 0.0004076782f;
		fConst485 = 2.0f * (0.0004076782f - fConst483);
		float fConst486 = 11.0520525f / fConst19;
		fConst487 = fConst486 + 1.4500711f;
		fConst488 = 2.0f * (1.4500711f - fConst486);
		float fConst489 = 50.06381f / fConst19;
		fConst490 = fConst489 + 0.9351402f;
		fConst491 = 2.0f * (0.9351402f - fConst489);
		fConst492 = 2.0f * (0.9351402f - fConst33);
		fConst493 = (fConst35 + -0.15748216f) / fConst31 + 0.9351402f;
		fConst494 = 1.0f / ((fConst35 + 0.15748216f) / fConst31 + 0.9351402f);
		fConst495 = 2.0f * (1.4500711f - fConst33);
		fConst496 = (fConst35 + -0.74313045f) / fConst31 + 1.4500711f;
		fConst497 = 1.0f / ((fConst35 + 0.74313045f) / fConst31 + 1.4500711f);
		fConst498 = 2.0f * (4.0767817f - fConst33);
		fConst499 = (fConst35 + -3.1897273f) / fConst31 + 4.0767817f;
		fConst500 = 1.0f / ((fConst35 + 3.1897273f) / fConst31 + 4.0767817f);
		float fConst501 = 0.0017661728f / fConst32;
		fConst502 = fConst501 + 0.0004076782f;
		fConst503 = 2.0f * (0.0004076782f - fConst501);
		float fConst504 = 11.0520525f / fConst32;
		fConst505 = fConst504 + 1.4500711f;
		fConst506 = 2.0f * (1.4500711f - fConst504);
		float fConst507 = 50.06381f / fConst32;
		fConst508 = fConst507 + 0.9351402f;
		fConst509 = 2.0f * (0.9351402f - fConst507);
		fConst510 = 2.0f * (0.9351402f - fConst46);
		fConst511 = (fConst48 + -0.15748216f) / fConst44 + 0.9351402f;
		fConst512 = 1.0f / ((fConst48 + 0.15748216f) / fConst44 + 0.9351402f);
		fConst513 = 2.0f * (1.4500711f - fConst46);
		fConst514 = (fConst48 + -0.74313045f) / fConst44 + 1.4500711f;
		fConst515 = 1.0f / ((fConst48 + 0.74313045f) / fConst44 + 1.4500711f);
		fConst516 = 2.0f * (4.0767817f - fConst46);
		fConst517 = (fConst48 + -3.1897273f) / fConst44 + 4.0767817f;
		fConst518 = 1.0f / ((fConst48 + 3.1897273f) / fConst44 + 4.0767817f);
		float fConst519 = 0.0017661728f / fConst45;
		fConst520 = fConst519 + 0.0004076782f;
		fConst521 = 2.0f * (0.0004076782f - fConst519);
		float fConst522 = 11.0520525f / fConst45;
		fConst523 = fConst522 + 1.4500711f;
		fConst524 = 2.0f * (1.4500711f - fConst522);
		float fConst525 = 50.06381f / fConst45;
		fConst526 = fConst525 + 0.9351402f;
		fConst527 = 2.0f * (0.9351402f - fConst525);
		fConst528 = 2.0f * (0.9351402f - fConst59);
		fConst529 = (fConst61 + -0.15748216f) / fConst57 + 0.9351402f;
		fConst530 = 1.0f / ((fConst61 + 0.15748216f) / fConst57 + 0.9351402f);
		fConst531 = 2.0f * (1.4500711f - fConst59);
		fConst532 = (fConst61 + -0.74313045f) / fConst57 + 1.4500711f;
		fConst533 = 1.0f / ((fConst61 + 0.74313045f) / fConst57 + 1.4500711f);
		fConst534 = 2.0f * (4.0767817f - fConst59);
		fConst535 = (fConst61 + -3.1897273f) / fConst57 + 4.0767817f;
		fConst536 = 1.0f / ((fConst61 + 3.1897273f) / fConst57 + 4.0767817f);
		float fConst537 = 0.0017661728f / fConst58;
		fConst538 = fConst537 + 0.0004076782f;
		fConst539 = 2.0f * (0.0004076782f - fConst537);
		float fConst540 = 11.0520525f / fConst58;
		fConst541 = fConst540 + 1.4500711f;
		fConst542 = 2.0f * (1.4500711f - fConst540);
		float fConst543 = 50.06381f / fConst58;
		fConst544 = fConst543 + 0.9351402f;
		fConst545 = 2.0f * (0.9351402f - fConst543);
		fConst546 = 2.0f * (0.9351402f - fConst72);
		fConst547 = (fConst74 + -0.15748216f) / fConst70 + 0.9351402f;
		fConst548 = 1.0f / ((fConst74 + 0.15748216f) / fConst70 + 0.9351402f);
		fConst549 = 2.0f * (1.4500711f - fConst72);
		fConst550 = (fConst74 + -0.74313045f) / fConst70 + 1.4500711f;
		fConst551 = 1.0f / ((fConst74 + 0.74313045f) / fConst70 + 1.4500711f);
		fConst552 = 2.0f * (4.0767817f - fConst72);
		fConst553 = (fConst74 + -3.1897273f) / fConst70 + 4.0767817f;
		fConst554 = 1.0f / ((fConst74 + 3.1897273f) / fConst70 + 4.0767817f);
		float fConst555 = 0.0017661728f / fConst71;
		fConst556 = fConst555 + 0.0004076782f;
		fConst557 = 2.0f * (0.0004076782f - fConst555);
		float fConst558 = 11.0520525f / fConst71;
		fConst559 = fConst558 + 1.4500711f;
		fConst560 = 2.0f * (1.4500711f - fConst558);
		float fConst561 = 50.06381f / fConst71;
		fConst562 = fConst561 + 0.9351402f;
		fConst563 = 2.0f * (0.9351402f - fConst561);
		fConst564 = 2.0f * (0.9351402f - fConst85);
		fConst565 = (fConst87 + -0.15748216f) / fConst83 + 0.9351402f;
		fConst566 = 1.0f / ((fConst87 + 0.15748216f) / fConst83 + 0.9351402f);
		fConst567 = 2.0f * (1.4500711f - fConst85);
		fConst568 = (fConst87 + -0.74313045f) / fConst83 + 1.4500711f;
		fConst569 = 1.0f / ((fConst87 + 0.74313045f) / fConst83 + 1.4500711f);
		fConst570 = 2.0f * (4.0767817f - fConst85);
		fConst571 = (fConst87 + -3.1897273f) / fConst83 + 4.0767817f;
		fConst572 = 1.0f / ((fConst87 + 3.1897273f) / fConst83 + 4.0767817f);
		float fConst573 = 0.0017661728f / fConst84;
		fConst574 = fConst573 + 0.0004076782f;
		fConst575 = 2.0f * (0.0004076782f - fConst573);
		float fConst576 = 11.0520525f / fConst84;
		fConst577 = fConst576 + 1.4500711f;
		fConst578 = 2.0f * (1.4500711f - fConst576);
		float fConst579 = 50.06381f / fConst84;
		fConst580 = fConst579 + 0.9351402f;
		fConst581 = 2.0f * (0.9351402f - fConst579);
		fConst582 = 2.0f * (0.9351402f - fConst98);
		fConst583 = (fConst100 + -0.15748216f) / fConst96 + 0.9351402f;
		fConst584 = 1.0f / ((fConst100 + 0.15748216f) / fConst96 + 0.9351402f);
		fConst585 = 2.0f * (1.4500711f - fConst98);
		fConst586 = (fConst100 + -0.74313045f) / fConst96 + 1.4500711f;
		fConst587 = 1.0f / ((fConst100 + 0.74313045f) / fConst96 + 1.4500711f);
		fConst588 = 2.0f * (4.0767817f - fConst98);
		fConst589 = (fConst100 + -3.1897273f) / fConst96 + 4.0767817f;
		fConst590 = 1.0f / ((fConst100 + 3.1897273f) / fConst96 + 4.0767817f);
		float fConst591 = 0.0017661728f / fConst97;
		fConst592 = fConst591 + 0.0004076782f;
		fConst593 = 2.0f * (0.0004076782f - fConst591);
		float fConst594 = 11.0520525f / fConst97;
		fConst595 = fConst594 + 1.4500711f;
		fConst596 = 2.0f * (1.4500711f - fConst594);
		float fConst597 = 50.06381f / fConst97;
		fConst598 = fConst597 + 0.9351402f;
		fConst599 = 2.0f * (0.9351402f - fConst597);
		fConst600 = 2.0f * (0.9351402f - fConst111);
		fConst601 = (fConst113 + -0.15748216f) / fConst109 + 0.9351402f;
		fConst602 = 1.0f / ((fConst113 + 0.15748216f) / fConst109 + 0.9351402f);
		fConst603 = 2.0f * (1.4500711f - fConst111);
		fConst604 = (fConst113 + -0.74313045f) / fConst109 + 1.4500711f;
		fConst605 = 1.0f / ((fConst113 + 0.74313045f) / fConst109 + 1.4500711f);
		fConst606 = 2.0f * (4.0767817f - fConst111);
		fConst607 = (fConst113 + -3.1897273f) / fConst109 + 4.0767817f;
		fConst608 = 1.0f / ((fConst113 + 3.1897273f) / fConst109 + 4.0767817f);
		float fConst609 = 0.0017661728f / fConst110;
		fConst610 = fConst609 + 0.0004076782f;
		fConst611 = 2.0f * (0.0004076782f - fConst609);
		float fConst612 = 11.0520525f / fConst110;
		fConst613 = fConst612 + 1.4500711f;
		fConst614 = 2.0f * (1.4500711f - fConst612);
		float fConst615 = 50.06381f / fConst110;
		fConst616 = fConst615 + 0.9351402f;
		fConst617 = 2.0f * (0.9351402f - fConst615);
		fConst618 = 2.0f * (0.9351402f - fConst124);
		fConst619 = (fConst126 + -0.15748216f) / fConst122 + 0.9351402f;
		fConst620 = 1.0f / ((fConst126 + 0.15748216f) / fConst122 + 0.9351402f);
		fConst621 = 2.0f * (1.4500711f - fConst124);
		fConst622 = (fConst126 + -0.74313045f) / fConst122 + 1.4500711f;
		fConst623 = 1.0f / ((fConst126 + 0.74313045f) / fConst122 + 1.4500711f);
		fConst624 = 2.0f * (4.0767817f - fConst124);
		fConst625 = (fConst126 + -3.1897273f) / fConst122 + 4.0767817f;
		fConst626 = 1.0f / ((fConst126 + 3.1897273f) / fConst122 + 4.0767817f);
		float fConst627 = 0.0017661728f / fConst123;
		fConst628 = fConst627 + 0.0004076782f;
		fConst629 = 2.0f * (0.0004076782f - fConst627);
		float fConst630 = 11.0520525f / fConst123;
		fConst631 = fConst630 + 1.4500711f;
		fConst632 = 2.0f * (1.4500711f - fConst630);
		float fConst633 = 50.06381f / fConst123;
		fConst634 = fConst633 + 0.9351402f;
		fConst635 = 2.0f * (0.9351402f - fConst633);
		fConst636 = 2.0f * (0.9351402f - fConst137);
		fConst637 = (fConst139 + -0.15748216f) / fConst135 + 0.9351402f;
		fConst638 = 1.0f / ((fConst139 + 0.15748216f) / fConst135 + 0.9351402f);
		fConst639 = 2.0f * (1.4500711f - fConst137);
		fConst640 = (fConst139 + -0.74313045f) / fConst135 + 1.4500711f;
		fConst641 = 1.0f / ((fConst139 + 0.74313045f) / fConst135 + 1.4500711f);
		fConst642 = 2.0f * (4.0767817f - fConst137);
		fConst643 = (fConst139 + -3.1897273f) / fConst135 + 4.0767817f;
		fConst644 = 1.0f / ((fConst139 + 3.1897273f) / fConst135 + 4.0767817f);
		float fConst645 = 0.0017661728f / fConst136;
		fConst646 = fConst645 + 0.0004076782f;
		fConst647 = 2.0f * (0.0004076782f - fConst645);
		float fConst648 = 11.0520525f / fConst136;
		fConst649 = fConst648 + 1.4500711f;
		fConst650 = 2.0f * (1.4500711f - fConst648);
		float fConst651 = 50.06381f / fConst136;
		fConst652 = fConst651 + 0.9351402f;
		fConst653 = 2.0f * (0.9351402f - fConst651);
		fConst654 = 2.0f * (0.9351402f - fConst150);
		fConst655 = (fConst152 + -0.15748216f) / fConst148 + 0.9351402f;
		fConst656 = 1.0f / ((fConst152 + 0.15748216f) / fConst148 + 0.9351402f);
		fConst657 = 2.0f * (1.4500711f - fConst150);
		fConst658 = (fConst152 + -0.74313045f) / fConst148 + 1.4500711f;
		fConst659 = 1.0f / ((fConst152 + 0.74313045f) / fConst148 + 1.4500711f);
		fConst660 = 2.0f * (4.0767817f - fConst150);
		fConst661 = (fConst152 + -3.1897273f) / fConst148 + 4.0767817f;
		fConst662 = 1.0f / ((fConst152 + 3.1897273f) / fConst148 + 4.0767817f);
		float fConst663 = 0.0017661728f / fConst149;
		fConst664 = fConst663 + 0.0004076782f;
		fConst665 = 2.0f * (0.0004076782f - fConst663);
		float fConst666 = 11.0520525f / fConst149;
		fConst667 = fConst666 + 1.4500711f;
		fConst668 = 2.0f * (1.4500711f - fConst666);
		float fConst669 = 50.06381f / fConst149;
		fConst670 = fConst669 + 0.9351402f;
		fConst671 = 2.0f * (0.9351402f - fConst669);
		fConst672 = 2.0f * (0.9351402f - fConst163);
		fConst673 = (fConst165 + -0.15748216f) / fConst161 + 0.9351402f;
		fConst674 = 1.0f / ((fConst165 + 0.15748216f) / fConst161 + 0.9351402f);
		fConst675 = 2.0f * (1.4500711f - fConst163);
		fConst676 = (fConst165 + -0.74313045f) / fConst161 + 1.4500711f;
		fConst677 = 1.0f / ((fConst165 + 0.74313045f) / fConst161 + 1.4500711f);
		fConst678 = 2.0f * (4.0767817f - fConst163);
		fConst679 = (fConst165 + -3.1897273f) / fConst161 + 4.0767817f;
		fConst680 = 1.0f / ((fConst165 + 3.1897273f) / fConst161 + 4.0767817f);
		float fConst681 = 0.0017661728f / fConst162;
		fConst682 = fConst681 + 0.0004076782f;
		fConst683 = 2.0f * (0.0004076782f - fConst681);
		float fConst684 = 11.0520525f / fConst162;
		fConst685 = fConst684 + 1.4500711f;
		fConst686 = 2.0f * (1.4500711f - fConst684);
		float fConst687 = 50.06381f / fConst162;
		fConst688 = fConst687 + 0.9351402f;
		fConst689 = 2.0f * (0.9351402f - fConst687);
		fConst690 = 2.0f * (0.9351402f - fConst176);
		fConst691 = (fConst178 + -0.15748216f) / fConst174 + 0.9351402f;
		fConst692 = 1.0f / ((fConst178 + 0.15748216f) / fConst174 + 0.9351402f);
		fConst693 = 2.0f * (1.4500711f - fConst176);
		fConst694 = (fConst178 + -0.74313045f) / fConst174 + 1.4500711f;
		fConst695 = 1.0f / ((fConst178 + 0.74313045f) / fConst174 + 1.4500711f);
		fConst696 = 2.0f * (4.0767817f - fConst176);
		fConst697 = (fConst178 + -3.1897273f) / fConst174 + 4.0767817f;
		fConst698 = 1.0f / ((fConst178 + 3.1897273f) / fConst174 + 4.0767817f);
		float fConst699 = 0.0017661728f / fConst175;
		fConst700 = fConst699 + 0.0004076782f;
		fConst701 = 2.0f * (0.0004076782f - fConst699);
		float fConst702 = 11.0520525f / fConst175;
		fConst703 = fConst702 + 1.4500711f;
		fConst704 = 2.0f * (1.4500711f - fConst702);
		float fConst705 = 50.06381f / fConst175;
		fConst706 = fConst705 + 0.9351402f;
		fConst707 = 2.0f * (0.9351402f - fConst705);
		fConst708 = 2.0f * (0.9351402f - fConst189);
		fConst709 = (fConst191 + -0.15748216f) / fConst187 + 0.9351402f;
		fConst710 = 1.0f / ((fConst191 + 0.15748216f) / fConst187 + 0.9351402f);
		fConst711 = 2.0f * (1.4500711f - fConst189);
		fConst712 = (fConst191 + -0.74313045f) / fConst187 + 1.4500711f;
		fConst713 = 1.0f / ((fConst191 + 0.74313045f) / fConst187 + 1.4500711f);
		fConst714 = 2.0f * (4.0767817f - fConst189);
		fConst715 = (fConst191 + -3.1897273f) / fConst187 + 4.0767817f;
		fConst716 = 1.0f / ((fConst191 + 3.1897273f) / fConst187 + 4.0767817f);
		float fConst717 = 0.0017661728f / fConst188;
		fConst718 = fConst717 + 0.0004076782f;
		fConst719 = 2.0f * (0.0004076782f - fConst717);
		float fConst720 = 11.0520525f / fConst188;
		fConst721 = fConst720 + 1.4500711f;
		fConst722 = 2.0f * (1.4500711f - fConst720);
		float fConst723 = 50.06381f / fConst188;
		fConst724 = fConst723 + 0.9351402f;
		fConst725 = 2.0f * (0.9351402f - fConst723);
		fConst726 = 2.0f * (0.9351402f - fConst202);
		fConst727 = (fConst204 + -0.15748216f) / fConst200 + 0.9351402f;
		fConst728 = 1.0f / ((fConst204 + 0.15748216f) / fConst200 + 0.9351402f);
		fConst729 = 2.0f * (1.4500711f - fConst202);
		fConst730 = (fConst204 + -0.74313045f) / fConst200 + 1.4500711f;
		fConst731 = 1.0f / ((fConst204 + 0.74313045f) / fConst200 + 1.4500711f);
		fConst732 = 2.0f * (4.0767817f - fConst202);
		fConst733 = (fConst204 + -3.1897273f) / fConst200 + 4.0767817f;
		fConst734 = 1.0f / ((fConst204 + 3.1897273f) / fConst200 + 4.0767817f);
		float fConst735 = 0.0017661728f / fConst201;
		fConst736 = fConst735 + 0.0004076782f;
		fConst737 = 2.0f * (0.0004076782f - fConst735);
		float fConst738 = 11.0520525f / fConst201;
		fConst739 = fConst738 + 1.4500711f;
		fConst740 = 2.0f * (1.4500711f - fConst738);
		float fConst741 = 50.06381f / fConst201;
		fConst742 = fConst741 + 0.9351402f;
		fConst743 = 2.0f * (0.9351402f - fConst741);
		fConst744 = 2.0f * (0.9351402f - fConst215);
		fConst745 = (fConst217 + -0.15748216f) / fConst213 + 0.9351402f;
		fConst746 = 1.0f / ((fConst217 + 0.15748216f) / fConst213 + 0.9351402f);
		fConst747 = 2.0f * (1.4500711f - fConst215);
		fConst748 = (fConst217 + -0.74313045f) / fConst213 + 1.4500711f;
		fConst749 = 1.0f / ((fConst217 + 0.74313045f) / fConst213 + 1.4500711f);
		fConst750 = 2.0f * (4.0767817f - fConst215);
		fConst751 = (fConst217 + -3.1897273f) / fConst213 + 4.0767817f;
		fConst752 = 1.0f / ((fConst217 + 3.1897273f) / fConst213 + 4.0767817f);
		float fConst753 = 0.0017661728f / fConst214;
		fConst754 = fConst753 + 0.0004076782f;
		fConst755 = 2.0f * (0.0004076782f - fConst753);
		float fConst756 = 11.0520525f / fConst214;
		fConst757 = fConst756 + 1.4500711f;
		fConst758 = 2.0f * (1.4500711f - fConst756);
		float fConst759 = 50.06381f / fConst214;
		fConst760 = fConst759 + 0.9351402f;
		fConst761 = 2.0f * (0.9351402f - fConst759);
		fConst762 = 2.0f * (0.9351402f - fConst228);
		fConst763 = (fConst230 + -0.15748216f) / fConst226 + 0.9351402f;
		fConst764 = 1.0f / ((fConst230 + 0.15748216f) / fConst226 + 0.9351402f);
		fConst765 = 2.0f * (1.4500711f - fConst228);
		fConst766 = (fConst230 + -0.74313045f) / fConst226 + 1.4500711f;
		fConst767 = 1.0f / ((fConst230 + 0.74313045f) / fConst226 + 1.4500711f);
		fConst768 = 2.0f * (4.0767817f - fConst228);
		fConst769 = (fConst230 + -3.1897273f) / fConst226 + 4.0767817f;
		fConst770 = 1.0f / ((fConst230 + 3.1897273f) / fConst226 + 4.0767817f);
		float fConst771 = 0.0017661728f / fConst227;
		fConst772 = fConst771 + 0.0004076782f;
		fConst773 = 2.0f * (0.0004076782f - fConst771);
		float fConst774 = 11.0520525f / fConst227;
		fConst775 = fConst774 + 1.4500711f;
		fConst776 = 2.0f * (1.4500711f - fConst774);
		float fConst777 = 50.06381f / fConst227;
		fConst778 = fConst777 + 0.9351402f;
		fConst779 = 2.0f * (0.9351402f - fConst777);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(138.0f);
		fCheckbox0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.08f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(6.0f);
		fHslider4 = FAUSTFLOAT(0.05f);
		fHslider5 = FAUSTFLOAT(0.5f);
		fHslider6 = FAUSTFLOAT(2.2e+02f);
		fHslider7 = FAUSTFLOAT(0.25f);
		fHslider8 = FAUSTFLOAT(-1e+01f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider9 = FAUSTFLOAT(1.2e+04f);
		fHslider10 = FAUSTFLOAT(4e+01f);
		fCheckbox1 = FAUSTFLOAT(0.0f);
		fCheckbox2 = FAUSTFLOAT(0.0f);
		fCheckbox3 = FAUSTFLOAT(0.0f);
		fCheckbox4 = FAUSTFLOAT(0.0f);
		fCheckbox5 = FAUSTFLOAT(0.0f);
		fCheckbox6 = FAUSTFLOAT(0.0f);
		fCheckbox7 = FAUSTFLOAT(0.0f);
		fCheckbox8 = FAUSTFLOAT(0.0f);
		fCheckbox9 = FAUSTFLOAT(0.0f);
		fCheckbox10 = FAUSTFLOAT(0.0f);
		fCheckbox11 = FAUSTFLOAT(0.0f);
		fCheckbox12 = FAUSTFLOAT(0.0f);
		fCheckbox13 = FAUSTFLOAT(0.0f);
		fCheckbox14 = FAUSTFLOAT(0.0f);
		fCheckbox15 = FAUSTFLOAT(0.0f);
		fCheckbox16 = FAUSTFLOAT(0.0f);
		fCheckbox17 = FAUSTFLOAT(0.0f);
		fHslider11 = FAUSTFLOAT(1.0f);
		fHslider12 = FAUSTFLOAT(1.0f);
		fHslider13 = FAUSTFLOAT(1.0f);
		fHslider14 = FAUSTFLOAT(1.0f);
		fHslider15 = FAUSTFLOAT(1.0f);
		fHslider16 = FAUSTFLOAT(1.0f);
		fHslider17 = FAUSTFLOAT(1.0f);
		fHslider18 = FAUSTFLOAT(1.0f);
		fHslider19 = FAUSTFLOAT(1.0f);
		fHslider20 = FAUSTFLOAT(1.0f);
		fHslider21 = FAUSTFLOAT(1.0f);
		fHslider22 = FAUSTFLOAT(1.0f);
		fHslider23 = FAUSTFLOAT(1.0f);
		fHslider24 = FAUSTFLOAT(1.0f);
		fHslider25 = FAUSTFLOAT(1.0f);
		fHslider26 = FAUSTFLOAT(1.0f);
		fHslider27 = FAUSTFLOAT(0.0f);
		fHslider28 = FAUSTFLOAT(0.0f);
		fHslider29 = FAUSTFLOAT(0.0f);
		fHslider30 = FAUSTFLOAT(0.0f);
		fHslider31 = FAUSTFLOAT(0.0f);
		fHslider32 = FAUSTFLOAT(0.0f);
		fHslider33 = FAUSTFLOAT(0.0f);
		fHslider34 = FAUSTFLOAT(0.0f);
		fHslider35 = FAUSTFLOAT(0.0f);
		fHslider36 = FAUSTFLOAT(0.0f);
		fHslider37 = FAUSTFLOAT(0.0f);
		fHslider38 = FAUSTFLOAT(0.0f);
		fHslider39 = FAUSTFLOAT(0.0f);
		fHslider40 = FAUSTFLOAT(0.0f);
		fHslider41 = FAUSTFLOAT(0.0f);
		fHslider42 = FAUSTFLOAT(0.0f);
		fHslider43 = FAUSTFLOAT(8.0f);
		fHslider44 = FAUSTFLOAT(0.35f);
		fHslider45 = FAUSTFLOAT(0.0f);
		fHslider46 = FAUSTFLOAT(0.0f);
		fHslider47 = FAUSTFLOAT(0.0f);
		fHslider48 = FAUSTFLOAT(0.0f);
		fHslider49 = FAUSTFLOAT(0.0f);
		fHslider50 = FAUSTFLOAT(0.0f);
		fHslider51 = FAUSTFLOAT(0.0f);
		fHslider52 = FAUSTFLOAT(0.0f);
		fHslider53 = FAUSTFLOAT(0.0f);
		fHslider54 = FAUSTFLOAT(0.0f);
		fHslider55 = FAUSTFLOAT(0.0f);
		fHslider56 = FAUSTFLOAT(0.0f);
		fHslider57 = FAUSTFLOAT(0.0f);
		fHslider58 = FAUSTFLOAT(0.0f);
		fHslider59 = FAUSTFLOAT(0.0f);
		fHslider60 = FAUSTFLOAT(0.0f);
		fHslider61 = FAUSTFLOAT(8.0f);
		fHslider62 = FAUSTFLOAT(0.3f);
		fHslider63 = FAUSTFLOAT(2.1e+03f);
		fHslider64 = FAUSTFLOAT(0.26f);
		fHslider65 = FAUSTFLOAT(1.0f);
		fHslider66 = FAUSTFLOAT(-8.0f);
		fCheckbox18 = FAUSTFLOAT(0.0f);
		fCheckbox19 = FAUSTFLOAT(0.0f);
		fCheckbox20 = FAUSTFLOAT(0.0f);
		fCheckbox21 = FAUSTFLOAT(0.0f);
		fCheckbox22 = FAUSTFLOAT(0.0f);
		fCheckbox23 = FAUSTFLOAT(0.0f);
		fCheckbox24 = FAUSTFLOAT(0.0f);
		fCheckbox25 = FAUSTFLOAT(0.0f);
		fCheckbox26 = FAUSTFLOAT(0.0f);
		fCheckbox27 = FAUSTFLOAT(0.0f);
		fCheckbox28 = FAUSTFLOAT(0.0f);
		fCheckbox29 = FAUSTFLOAT(0.0f);
		fCheckbox30 = FAUSTFLOAT(0.0f);
		fCheckbox31 = FAUSTFLOAT(0.0f);
		fCheckbox32 = FAUSTFLOAT(0.0f);
		fCheckbox33 = FAUSTFLOAT(0.0f);
		fCheckbox34 = FAUSTFLOAT(0.0f);
		fHslider67 = FAUSTFLOAT(1.0f);
		fHslider68 = FAUSTFLOAT(1.0f);
		fHslider69 = FAUSTFLOAT(1.0f);
		fHslider70 = FAUSTFLOAT(1.0f);
		fHslider71 = FAUSTFLOAT(1.0f);
		fHslider72 = FAUSTFLOAT(1.0f);
		fHslider73 = FAUSTFLOAT(1.0f);
		fHslider74 = FAUSTFLOAT(1.0f);
		fHslider75 = FAUSTFLOAT(1.0f);
		fHslider76 = FAUSTFLOAT(1.0f);
		fHslider77 = FAUSTFLOAT(1.0f);
		fHslider78 = FAUSTFLOAT(1.0f);
		fHslider79 = FAUSTFLOAT(1.0f);
		fHslider80 = FAUSTFLOAT(1.0f);
		fHslider81 = FAUSTFLOAT(1.0f);
		fHslider82 = FAUSTFLOAT(1.0f);
		fHslider83 = FAUSTFLOAT(0.0f);
		fHslider84 = FAUSTFLOAT(0.0f);
		fHslider85 = FAUSTFLOAT(0.0f);
		fHslider86 = FAUSTFLOAT(0.0f);
		fHslider87 = FAUSTFLOAT(0.0f);
		fHslider88 = FAUSTFLOAT(0.0f);
		fHslider89 = FAUSTFLOAT(0.0f);
		fHslider90 = FAUSTFLOAT(0.0f);
		fHslider91 = FAUSTFLOAT(0.0f);
		fHslider92 = FAUSTFLOAT(0.0f);
		fHslider93 = FAUSTFLOAT(0.0f);
		fHslider94 = FAUSTFLOAT(0.0f);
		fHslider95 = FAUSTFLOAT(0.0f);
		fHslider96 = FAUSTFLOAT(0.0f);
		fHslider97 = FAUSTFLOAT(0.0f);
		fHslider98 = FAUSTFLOAT(0.0f);
		fHslider99 = FAUSTFLOAT(1.2e+04f);
		fHslider100 = FAUSTFLOAT(8e+02f);
		fVslider0 = FAUSTFLOAT(0.0f);
		fVslider1 = FAUSTFLOAT(0.6f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fVslider2 = FAUSTFLOAT(0.1f);
		fCheckbox35 = FAUSTFLOAT(0.0f);
		fHslider101 = FAUSTFLOAT(0.25f);
		fHslider102 = FAUSTFLOAT(0.0f);
		fHslider103 = FAUSTFLOAT(0.0f);
		fHslider104 = FAUSTFLOAT(0.0f);
		fHslider105 = FAUSTFLOAT(0.0f);
		fHslider106 = FAUSTFLOAT(0.0f);
		fHslider107 = FAUSTFLOAT(0.0f);
		fHslider108 = FAUSTFLOAT(0.0f);
		fHslider109 = FAUSTFLOAT(0.0f);
		fHslider110 = FAUSTFLOAT(0.0f);
		fHslider111 = FAUSTFLOAT(0.0f);
		fHslider112 = FAUSTFLOAT(0.0f);
		fHslider113 = FAUSTFLOAT(0.0f);
		fHslider114 = FAUSTFLOAT(0.0f);
		fHslider115 = FAUSTFLOAT(0.0f);
		fHslider116 = FAUSTFLOAT(0.0f);
		fHslider117 = FAUSTFLOAT(0.0f);
		fHslider118 = FAUSTFLOAT(12342.0f);
		fHslider119 = FAUSTFLOAT(5134.0f);
		fHslider120 = FAUSTFLOAT(0.45f);
		fHslider121 = FAUSTFLOAT(1.8e+02f);
		fHslider122 = FAUSTFLOAT(1.0f);
		fHslider123 = FAUSTFLOAT(-9.0f);
		fHslider124 = FAUSTFLOAT(0.35f);
		fCheckbox36 = FAUSTFLOAT(0.0f);
		fCheckbox37 = FAUSTFLOAT(0.0f);
		fCheckbox38 = FAUSTFLOAT(0.0f);
		fCheckbox39 = FAUSTFLOAT(0.0f);
		fCheckbox40 = FAUSTFLOAT(0.0f);
		fCheckbox41 = FAUSTFLOAT(0.0f);
		fCheckbox42 = FAUSTFLOAT(0.0f);
		fCheckbox43 = FAUSTFLOAT(0.0f);
		fCheckbox44 = FAUSTFLOAT(0.0f);
		fCheckbox45 = FAUSTFLOAT(0.0f);
		fCheckbox46 = FAUSTFLOAT(0.0f);
		fCheckbox47 = FAUSTFLOAT(0.0f);
		fCheckbox48 = FAUSTFLOAT(0.0f);
		fCheckbox49 = FAUSTFLOAT(0.0f);
		fCheckbox50 = FAUSTFLOAT(0.0f);
		fCheckbox51 = FAUSTFLOAT(0.0f);
		fCheckbox52 = FAUSTFLOAT(0.0f);
		fHslider125 = FAUSTFLOAT(1.0f);
		fHslider126 = FAUSTFLOAT(1.0f);
		fHslider127 = FAUSTFLOAT(1.0f);
		fHslider128 = FAUSTFLOAT(1.0f);
		fHslider129 = FAUSTFLOAT(1.0f);
		fHslider130 = FAUSTFLOAT(1.0f);
		fHslider131 = FAUSTFLOAT(1.0f);
		fHslider132 = FAUSTFLOAT(1.0f);
		fHslider133 = FAUSTFLOAT(1.0f);
		fHslider134 = FAUSTFLOAT(1.0f);
		fHslider135 = FAUSTFLOAT(1.0f);
		fHslider136 = FAUSTFLOAT(1.0f);
		fHslider137 = FAUSTFLOAT(1.0f);
		fHslider138 = FAUSTFLOAT(1.0f);
		fHslider139 = FAUSTFLOAT(1.0f);
		fHslider140 = FAUSTFLOAT(1.0f);
		fHslider141 = FAUSTFLOAT(0.0f);
		fHslider142 = FAUSTFLOAT(0.0f);
		fHslider143 = FAUSTFLOAT(0.0f);
		fHslider144 = FAUSTFLOAT(0.0f);
		fHslider145 = FAUSTFLOAT(0.0f);
		fHslider146 = FAUSTFLOAT(0.0f);
		fHslider147 = FAUSTFLOAT(0.0f);
		fHslider148 = FAUSTFLOAT(0.0f);
		fHslider149 = FAUSTFLOAT(0.0f);
		fHslider150 = FAUSTFLOAT(0.0f);
		fHslider151 = FAUSTFLOAT(0.0f);
		fHslider152 = FAUSTFLOAT(0.0f);
		fHslider153 = FAUSTFLOAT(0.0f);
		fHslider154 = FAUSTFLOAT(0.0f);
		fHslider155 = FAUSTFLOAT(0.0f);
		fHslider156 = FAUSTFLOAT(0.0f);
		fVslider3 = FAUSTFLOAT(1575.4f);
		fVslider4 = FAUSTFLOAT(64.7f);
		fHslider157 = FAUSTFLOAT(0.4f);
		fHslider158 = FAUSTFLOAT(0.0f);
		fHslider159 = FAUSTFLOAT(0.0f);
		fHslider160 = FAUSTFLOAT(0.0f);
		fHslider161 = FAUSTFLOAT(0.0f);
		fHslider162 = FAUSTFLOAT(0.0f);
		fHslider163 = FAUSTFLOAT(0.0f);
		fHslider164 = FAUSTFLOAT(0.0f);
		fHslider165 = FAUSTFLOAT(0.0f);
		fHslider166 = FAUSTFLOAT(0.0f);
		fHslider167 = FAUSTFLOAT(0.0f);
		fHslider168 = FAUSTFLOAT(0.0f);
		fHslider169 = FAUSTFLOAT(0.0f);
		fHslider170 = FAUSTFLOAT(0.0f);
		fHslider171 = FAUSTFLOAT(0.0f);
		fHslider172 = FAUSTFLOAT(0.0f);
		fHslider173 = FAUSTFLOAT(0.0f);
		fVslider5 = FAUSTFLOAT(0.475f);
		fVslider6 = FAUSTFLOAT(0.016f);
		fVslider7 = FAUSTFLOAT(2.0f);
		fHslider174 = FAUSTFLOAT(0.33f);
		fVslider8 = FAUSTFLOAT(0.0f);
		fVslider9 = FAUSTFLOAT(1.2f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fVslider10 = FAUSTFLOAT(0.25f);
		fCheckbox53 = FAUSTFLOAT(0.0f);
		fHslider175 = FAUSTFLOAT(432.0f);
		fVslider11 = FAUSTFLOAT(0.146f);
		fVslider12 = FAUSTFLOAT(0.99f);
		fVslider13 = FAUSTFLOAT(1e+01f);
		fHslider176 = FAUSTFLOAT(-7.0f);
		fVslider14 = FAUSTFLOAT(0.324f);
		fHslider177 = FAUSTFLOAT(1.4e+04f);
		fCheckbox54 = FAUSTFLOAT(0.0f);
		fCheckbox55 = FAUSTFLOAT(0.0f);
		fCheckbox56 = FAUSTFLOAT(0.0f);
		fCheckbox57 = FAUSTFLOAT(0.0f);
		fCheckbox58 = FAUSTFLOAT(0.0f);
		fCheckbox59 = FAUSTFLOAT(0.0f);
		fCheckbox60 = FAUSTFLOAT(0.0f);
		fCheckbox61 = FAUSTFLOAT(0.0f);
		fCheckbox62 = FAUSTFLOAT(0.0f);
		fCheckbox63 = FAUSTFLOAT(0.0f);
		fCheckbox64 = FAUSTFLOAT(0.0f);
		fCheckbox65 = FAUSTFLOAT(0.0f);
		fCheckbox66 = FAUSTFLOAT(0.0f);
		fCheckbox67 = FAUSTFLOAT(0.0f);
		fCheckbox68 = FAUSTFLOAT(0.0f);
		fCheckbox69 = FAUSTFLOAT(0.0f);
		fCheckbox70 = FAUSTFLOAT(0.0f);
		fHslider178 = FAUSTFLOAT(1.0f);
		fHslider179 = FAUSTFLOAT(1.0f);
		fHslider180 = FAUSTFLOAT(1.0f);
		fHslider181 = FAUSTFLOAT(1.0f);
		fHslider182 = FAUSTFLOAT(1.0f);
		fHslider183 = FAUSTFLOAT(1.0f);
		fHslider184 = FAUSTFLOAT(1.0f);
		fHslider185 = FAUSTFLOAT(1.0f);
		fHslider186 = FAUSTFLOAT(1.0f);
		fHslider187 = FAUSTFLOAT(1.0f);
		fHslider188 = FAUSTFLOAT(1.0f);
		fHslider189 = FAUSTFLOAT(1.0f);
		fHslider190 = FAUSTFLOAT(1.0f);
		fHslider191 = FAUSTFLOAT(1.0f);
		fHslider192 = FAUSTFLOAT(1.0f);
		fHslider193 = FAUSTFLOAT(1.0f);
		fHslider194 = FAUSTFLOAT(0.0f);
		fHslider195 = FAUSTFLOAT(0.0f);
		fHslider196 = FAUSTFLOAT(0.0f);
		fHslider197 = FAUSTFLOAT(0.0f);
		fHslider198 = FAUSTFLOAT(0.0f);
		fHslider199 = FAUSTFLOAT(0.0f);
		fHslider200 = FAUSTFLOAT(0.0f);
		fHslider201 = FAUSTFLOAT(0.0f);
		fHslider202 = FAUSTFLOAT(0.0f);
		fHslider203 = FAUSTFLOAT(0.0f);
		fHslider204 = FAUSTFLOAT(0.0f);
		fHslider205 = FAUSTFLOAT(0.0f);
		fHslider206 = FAUSTFLOAT(0.0f);
		fHslider207 = FAUSTFLOAT(0.0f);
		fHslider208 = FAUSTFLOAT(0.0f);
		fHslider209 = FAUSTFLOAT(0.0f);
		fHslider210 = FAUSTFLOAT(0.25f);
		fHslider211 = FAUSTFLOAT(0.0f);
		fHslider212 = FAUSTFLOAT(0.0f);
		fHslider213 = FAUSTFLOAT(0.0f);
		fHslider214 = FAUSTFLOAT(0.0f);
		fHslider215 = FAUSTFLOAT(0.0f);
		fHslider216 = FAUSTFLOAT(0.0f);
		fHslider217 = FAUSTFLOAT(0.0f);
		fHslider218 = FAUSTFLOAT(0.0f);
		fHslider219 = FAUSTFLOAT(0.0f);
		fHslider220 = FAUSTFLOAT(0.0f);
		fHslider221 = FAUSTFLOAT(0.0f);
		fHslider222 = FAUSTFLOAT(0.0f);
		fHslider223 = FAUSTFLOAT(0.0f);
		fHslider224 = FAUSTFLOAT(0.0f);
		fHslider225 = FAUSTFLOAT(0.0f);
		fHslider226 = FAUSTFLOAT(0.0f);
		fHslider227 = FAUSTFLOAT(7e+03f);
		fHslider228 = FAUSTFLOAT(2.5f);
		fCheckbox71 = FAUSTFLOAT(0.0f);
		fCheckbox72 = FAUSTFLOAT(0.0f);
		fCheckbox73 = FAUSTFLOAT(0.0f);
		fCheckbox74 = FAUSTFLOAT(0.0f);
		fCheckbox75 = FAUSTFLOAT(0.0f);
		fCheckbox76 = FAUSTFLOAT(0.0f);
		fCheckbox77 = FAUSTFLOAT(0.0f);
		fCheckbox78 = FAUSTFLOAT(0.0f);
		fCheckbox79 = FAUSTFLOAT(0.0f);
		fCheckbox80 = FAUSTFLOAT(0.0f);
		fCheckbox81 = FAUSTFLOAT(0.0f);
		fCheckbox82 = FAUSTFLOAT(0.0f);
		fCheckbox83 = FAUSTFLOAT(0.0f);
		fCheckbox84 = FAUSTFLOAT(0.0f);
		fCheckbox85 = FAUSTFLOAT(0.0f);
		fCheckbox86 = FAUSTFLOAT(0.0f);
		fCheckbox87 = FAUSTFLOAT(0.0f);
		fHslider229 = FAUSTFLOAT(0.45f);
		fHslider230 = FAUSTFLOAT(0.09f);
		fHslider231 = FAUSTFLOAT(-1e+01f);
		fHslider232 = FAUSTFLOAT(0.72f);
		fHslider233 = FAUSTFLOAT(1.0f);
		fHslider234 = FAUSTFLOAT(1.0f);
		fHslider235 = FAUSTFLOAT(1.0f);
		fHslider236 = FAUSTFLOAT(1.0f);
		fHslider237 = FAUSTFLOAT(1.0f);
		fHslider238 = FAUSTFLOAT(1.0f);
		fHslider239 = FAUSTFLOAT(1.0f);
		fHslider240 = FAUSTFLOAT(1.0f);
		fHslider241 = FAUSTFLOAT(1.0f);
		fHslider242 = FAUSTFLOAT(1.0f);
		fHslider243 = FAUSTFLOAT(1.0f);
		fHslider244 = FAUSTFLOAT(1.0f);
		fHslider245 = FAUSTFLOAT(1.0f);
		fHslider246 = FAUSTFLOAT(1.0f);
		fHslider247 = FAUSTFLOAT(1.0f);
		fHslider248 = FAUSTFLOAT(1.0f);
		fHslider249 = FAUSTFLOAT(0.0f);
		fHslider250 = FAUSTFLOAT(0.0f);
		fHslider251 = FAUSTFLOAT(0.0f);
		fHslider252 = FAUSTFLOAT(0.0f);
		fHslider253 = FAUSTFLOAT(0.0f);
		fHslider254 = FAUSTFLOAT(0.0f);
		fHslider255 = FAUSTFLOAT(0.0f);
		fHslider256 = FAUSTFLOAT(0.0f);
		fHslider257 = FAUSTFLOAT(0.0f);
		fHslider258 = FAUSTFLOAT(0.0f);
		fHslider259 = FAUSTFLOAT(0.0f);
		fHslider260 = FAUSTFLOAT(0.0f);
		fHslider261 = FAUSTFLOAT(0.0f);
		fHslider262 = FAUSTFLOAT(0.0f);
		fHslider263 = FAUSTFLOAT(0.0f);
		fHslider264 = FAUSTFLOAT(0.0f);
		fHslider265 = FAUSTFLOAT(1.45e+04f);
		fHslider266 = FAUSTFLOAT(0.25f);
		fHslider267 = FAUSTFLOAT(0.0f);
		fHslider268 = FAUSTFLOAT(0.0f);
		fHslider269 = FAUSTFLOAT(0.0f);
		fHslider270 = FAUSTFLOAT(0.0f);
		fHslider271 = FAUSTFLOAT(0.0f);
		fHslider272 = FAUSTFLOAT(0.0f);
		fHslider273 = FAUSTFLOAT(0.0f);
		fHslider274 = FAUSTFLOAT(0.0f);
		fHslider275 = FAUSTFLOAT(0.0f);
		fHslider276 = FAUSTFLOAT(0.0f);
		fHslider277 = FAUSTFLOAT(0.0f);
		fHslider278 = FAUSTFLOAT(0.0f);
		fHslider279 = FAUSTFLOAT(0.0f);
		fHslider280 = FAUSTFLOAT(0.0f);
		fHslider281 = FAUSTFLOAT(0.0f);
		fHslider282 = FAUSTFLOAT(0.0f);
		fHslider283 = FAUSTFLOAT(7.6e+03f);
		fHslider284 = FAUSTFLOAT(0.3f);
		fHslider285 = FAUSTFLOAT(0.045f);
		fHslider286 = FAUSTFLOAT(0.35f);
		fHslider287 = FAUSTFLOAT(2.8f);
		fHslider288 = FAUSTFLOAT(-8.0f);
		fHslider289 = FAUSTFLOAT(0.8f);
		fHslider290 = FAUSTFLOAT(-2.0f);
		fHslider291 = FAUSTFLOAT(1e+04f);
		fHslider292 = FAUSTFLOAT(2.2f);
		fCheckbox88 = FAUSTFLOAT(0.0f);
		fCheckbox89 = FAUSTFLOAT(0.0f);
		fCheckbox90 = FAUSTFLOAT(0.0f);
		fCheckbox91 = FAUSTFLOAT(0.0f);
		fCheckbox92 = FAUSTFLOAT(0.0f);
		fCheckbox93 = FAUSTFLOAT(0.0f);
		fCheckbox94 = FAUSTFLOAT(0.0f);
		fCheckbox95 = FAUSTFLOAT(0.0f);
		fCheckbox96 = FAUSTFLOAT(0.0f);
		fCheckbox97 = FAUSTFLOAT(0.0f);
		fCheckbox98 = FAUSTFLOAT(0.0f);
		fCheckbox99 = FAUSTFLOAT(0.0f);
		fCheckbox100 = FAUSTFLOAT(0.0f);
		fCheckbox101 = FAUSTFLOAT(0.0f);
		fCheckbox102 = FAUSTFLOAT(0.0f);
		fCheckbox103 = FAUSTFLOAT(0.0f);
		fCheckbox104 = FAUSTFLOAT(0.0f);
		fHslider293 = FAUSTFLOAT(1.0f);
		fHslider294 = FAUSTFLOAT(1.0f);
		fHslider295 = FAUSTFLOAT(1.0f);
		fHslider296 = FAUSTFLOAT(1.0f);
		fHslider297 = FAUSTFLOAT(1.0f);
		fHslider298 = FAUSTFLOAT(1.0f);
		fHslider299 = FAUSTFLOAT(1.0f);
		fHslider300 = FAUSTFLOAT(1.0f);
		fHslider301 = FAUSTFLOAT(1.0f);
		fHslider302 = FAUSTFLOAT(1.0f);
		fHslider303 = FAUSTFLOAT(1.0f);
		fHslider304 = FAUSTFLOAT(1.0f);
		fHslider305 = FAUSTFLOAT(1.0f);
		fHslider306 = FAUSTFLOAT(1.0f);
		fHslider307 = FAUSTFLOAT(1.0f);
		fHslider308 = FAUSTFLOAT(1.0f);
		fHslider309 = FAUSTFLOAT(0.14f);
		fHslider310 = FAUSTFLOAT(0.22f);
		fHslider311 = FAUSTFLOAT(0.0f);
		fHslider312 = FAUSTFLOAT(0.0f);
		fHslider313 = FAUSTFLOAT(0.0f);
		fHslider314 = FAUSTFLOAT(0.0f);
		fHslider315 = FAUSTFLOAT(0.0f);
		fHslider316 = FAUSTFLOAT(0.0f);
		fHslider317 = FAUSTFLOAT(0.0f);
		fHslider318 = FAUSTFLOAT(0.0f);
		fHslider319 = FAUSTFLOAT(0.0f);
		fHslider320 = FAUSTFLOAT(0.0f);
		fHslider321 = FAUSTFLOAT(0.0f);
		fHslider322 = FAUSTFLOAT(0.0f);
		fHslider323 = FAUSTFLOAT(0.0f);
		fHslider324 = FAUSTFLOAT(0.0f);
		fHslider325 = FAUSTFLOAT(0.0f);
		fHslider326 = FAUSTFLOAT(0.0f);
		fHslider327 = FAUSTFLOAT(52.0f);
		fHslider328 = FAUSTFLOAT(0.48f);
		fHslider329 = FAUSTFLOAT(2.8e+02f);
		fHslider330 = FAUSTFLOAT(7e+01f);
		fHslider331 = FAUSTFLOAT(2.6e+02f);
		fHslider332 = FAUSTFLOAT(0.2f);
		fHslider333 = FAUSTFLOAT(1.15f);
		fHslider334 = FAUSTFLOAT(-12.0f);
		fCheckbox105 = FAUSTFLOAT(0.0f);
		fHslider335 = FAUSTFLOAT(0.0f);
		fHslider336 = FAUSTFLOAT(0.9f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec1[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec61[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec64[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec63[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec65[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec66[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec67[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec69[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec71[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec68[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = l16 + 1) {
			fRec72[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 3; l17 = l17 + 1) {
			fRec73[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec74[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec75[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec76[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec77[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec78[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec80[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec82[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec83[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec85[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec84[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec87[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec88[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec89[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec86[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec92[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec93[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec91[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec90[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec95[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec94[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 3; l38 = l38 + 1) {
			fRec81[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 3; l39 = l39 + 1) {
			fRec79[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec96[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec97[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec98[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec99[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec100[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec102[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec106[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec108[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec107[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec109[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec110[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec111[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec112[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec105[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec104[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec115[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec114[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec113[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec117[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec116[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec119[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec120[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec118[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec127[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec128[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			iRec129[l65] = 0;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec126[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec125[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec124[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec123[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec122[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec121[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 3; l72 = l72 + 1) {
			fRec103[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 3; l73 = l73 + 1) {
			fRec101[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec130[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec131[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec3[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec132[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec133[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec134[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec136[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec139[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec140[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec141[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec143[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec142[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec144[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec146[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec147[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec149[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec148[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec150[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec151[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec145[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			iRec152[l94] = 0;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec153[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec138[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec155[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec154[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 3; l99 = l99 + 1) {
			fRec137[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 3; l100 = l100 + 1) {
			fRec135[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec156[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec157[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec158[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec159[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec160[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec162[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec163[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec164[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 3; l109 = l109 + 1) {
			fRec166[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 3; l110 = l110 + 1) {
			fRec165[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 3; l111 = l111 + 1) {
			fRec161[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec167[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec168[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec170[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec171[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec169[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec172[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec173[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec175[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec176[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec178[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec180[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 2; l123 = l123 + 1) {
			fRec181[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec182[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 3; l125 = l125 + 1) {
			fRec183[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 3; l126 = l126 + 1) {
			fRec179[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = l127 + 1) {
			fRec184[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = l128 + 1) {
			fRec185[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 2; l129 = l129 + 1) {
			fRec186[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = l130 + 1) {
			fRec187[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = l131 + 1) {
			fRec188[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = l132 + 1) {
			fRec189[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 5; l133 = l133 + 1) {
			fRec177[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 5; l134 = l134 + 1) {
			fRec190[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = l135 + 1) {
			fRec191[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = l136 + 1) {
			fRec193[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = l137 + 1) {
			fRec194[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = l138 + 1) {
			fRec192[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 3; l139 = l139 + 1) {
			fRec174[l139] = 0.0f;
		}
		for (int l140 = 0; l140 < 2; l140 = l140 + 1) {
			fRec195[l140] = 0.0f;
		}
		for (int l141 = 0; l141 < 2; l141 = l141 + 1) {
			fRec196[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = l142 + 1) {
			fRec197[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = l143 + 1) {
			fRec198[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = l144 + 1) {
			fRec199[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = l145 + 1) {
			fRec201[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 2; l146 = l146 + 1) {
			fRec203[l146] = 0.0f;
		}
		for (int l147 = 0; l147 < 2; l147 = l147 + 1) {
			fRec204[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = l148 + 1) {
			fRec207[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 3; l149 = l149 + 1) {
			fRec206[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 3; l150 = l150 + 1) {
			fRec205[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = l151 + 1) {
			fRec208[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 2; l152 = l152 + 1) {
			fRec211[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 2; l153 = l153 + 1) {
			fRec212[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = l154 + 1) {
			fRec213[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = l155 + 1) {
			fRec210[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = l156 + 1) {
			fRec209[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = l157 + 1) {
			fRec214[l157] = 0.0f;
		}
		for (int l158 = 0; l158 < 2; l158 = l158 + 1) {
			fRec216[l158] = 0.0f;
		}
		for (int l159 = 0; l159 < 2; l159 = l159 + 1) {
			fRec215[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = l160 + 1) {
			fRec220[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = l161 + 1) {
			fRec219[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = l162 + 1) {
			fRec221[l162] = 0.0f;
		}
		for (int l163 = 0; l163 < 2; l163 = l163 + 1) {
			fRec218[l163] = 0.0f;
		}
		for (int l164 = 0; l164 < 2; l164 = l164 + 1) {
			fRec217[l164] = 0.0f;
		}
		for (int l165 = 0; l165 < 2; l165 = l165 + 1) {
			fRec223[l165] = 0.0f;
		}
		for (int l166 = 0; l166 < 2; l166 = l166 + 1) {
			fRec222[l166] = 0.0f;
		}
		for (int l167 = 0; l167 < 2; l167 = l167 + 1) {
			fRec224[l167] = 0.0f;
		}
		for (int l168 = 0; l168 < 3; l168 = l168 + 1) {
			fRec202[l168] = 0.0f;
		}
		for (int l169 = 0; l169 < 2; l169 = l169 + 1) {
			fVec4[l169] = 0.0f;
		}
		for (int l170 = 0; l170 < 2; l170 = l170 + 1) {
			fRec200[l170] = 0.0f;
		}
		for (int l171 = 0; l171 < 2; l171 = l171 + 1) {
			fRec225[l171] = 0.0f;
		}
		for (int l172 = 0; l172 < 2; l172 = l172 + 1) {
			fRec226[l172] = 0.0f;
		}
		for (int l173 = 0; l173 < 2; l173 = l173 + 1) {
			fRec60[l173] = 0.0f;
		}
		for (int l174 = 0; l174 < 2; l174 = l174 + 1) {
			fRec59[l174] = 0.0f;
		}
		for (int l175 = 0; l175 < 2; l175 = l175 + 1) {
			fVec5[l175] = 0.0f;
		}
		for (int l176 = 0; l176 < 2; l176 = l176 + 1) {
			fRec58[l176] = 0.0f;
		}
		for (int l177 = 0; l177 < 3; l177 = l177 + 1) {
			fRec57[l177] = 0.0f;
		}
		for (int l178 = 0; l178 < 3; l178 = l178 + 1) {
			fRec56[l178] = 0.0f;
		}
		for (int l179 = 0; l179 < 3; l179 = l179 + 1) {
			fRec55[l179] = 0.0f;
		}
		for (int l180 = 0; l180 < 3; l180 = l180 + 1) {
			fRec54[l180] = 0.0f;
		}
		for (int l181 = 0; l181 < 3; l181 = l181 + 1) {
			fRec53[l181] = 0.0f;
		}
		for (int l182 = 0; l182 < 3; l182 = l182 + 1) {
			fRec52[l182] = 0.0f;
		}
		for (int l183 = 0; l183 < 3; l183 = l183 + 1) {
			fRec51[l183] = 0.0f;
		}
		for (int l184 = 0; l184 < 3; l184 = l184 + 1) {
			fRec50[l184] = 0.0f;
		}
		for (int l185 = 0; l185 < 3; l185 = l185 + 1) {
			fRec49[l185] = 0.0f;
		}
		for (int l186 = 0; l186 < 3; l186 = l186 + 1) {
			fRec48[l186] = 0.0f;
		}
		for (int l187 = 0; l187 < 3; l187 = l187 + 1) {
			fRec47[l187] = 0.0f;
		}
		for (int l188 = 0; l188 < 3; l188 = l188 + 1) {
			fRec46[l188] = 0.0f;
		}
		for (int l189 = 0; l189 < 3; l189 = l189 + 1) {
			fRec45[l189] = 0.0f;
		}
		for (int l190 = 0; l190 < 3; l190 = l190 + 1) {
			fRec44[l190] = 0.0f;
		}
		for (int l191 = 0; l191 < 3; l191 = l191 + 1) {
			fRec43[l191] = 0.0f;
		}
		for (int l192 = 0; l192 < 3; l192 = l192 + 1) {
			fRec42[l192] = 0.0f;
		}
		for (int l193 = 0; l193 < 3; l193 = l193 + 1) {
			fRec41[l193] = 0.0f;
		}
		for (int l194 = 0; l194 < 3; l194 = l194 + 1) {
			fRec40[l194] = 0.0f;
		}
		for (int l195 = 0; l195 < 3; l195 = l195 + 1) {
			fRec39[l195] = 0.0f;
		}
		for (int l196 = 0; l196 < 3; l196 = l196 + 1) {
			fRec38[l196] = 0.0f;
		}
		for (int l197 = 0; l197 < 3; l197 = l197 + 1) {
			fRec37[l197] = 0.0f;
		}
		for (int l198 = 0; l198 < 3; l198 = l198 + 1) {
			fRec36[l198] = 0.0f;
		}
		for (int l199 = 0; l199 < 3; l199 = l199 + 1) {
			fRec35[l199] = 0.0f;
		}
		for (int l200 = 0; l200 < 3; l200 = l200 + 1) {
			fRec34[l200] = 0.0f;
		}
		for (int l201 = 0; l201 < 3; l201 = l201 + 1) {
			fRec33[l201] = 0.0f;
		}
		for (int l202 = 0; l202 < 3; l202 = l202 + 1) {
			fRec32[l202] = 0.0f;
		}
		for (int l203 = 0; l203 < 3; l203 = l203 + 1) {
			fRec31[l203] = 0.0f;
		}
		for (int l204 = 0; l204 < 3; l204 = l204 + 1) {
			fRec30[l204] = 0.0f;
		}
		for (int l205 = 0; l205 < 3; l205 = l205 + 1) {
			fRec29[l205] = 0.0f;
		}
		for (int l206 = 0; l206 < 3; l206 = l206 + 1) {
			fRec28[l206] = 0.0f;
		}
		for (int l207 = 0; l207 < 3; l207 = l207 + 1) {
			fRec27[l207] = 0.0f;
		}
		for (int l208 = 0; l208 < 3; l208 = l208 + 1) {
			fRec26[l208] = 0.0f;
		}
		for (int l209 = 0; l209 < 3; l209 = l209 + 1) {
			fRec25[l209] = 0.0f;
		}
		for (int l210 = 0; l210 < 3; l210 = l210 + 1) {
			fRec24[l210] = 0.0f;
		}
		for (int l211 = 0; l211 < 3; l211 = l211 + 1) {
			fRec23[l211] = 0.0f;
		}
		for (int l212 = 0; l212 < 3; l212 = l212 + 1) {
			fRec22[l212] = 0.0f;
		}
		for (int l213 = 0; l213 < 3; l213 = l213 + 1) {
			fRec21[l213] = 0.0f;
		}
		for (int l214 = 0; l214 < 3; l214 = l214 + 1) {
			fRec20[l214] = 0.0f;
		}
		for (int l215 = 0; l215 < 3; l215 = l215 + 1) {
			fRec19[l215] = 0.0f;
		}
		for (int l216 = 0; l216 < 3; l216 = l216 + 1) {
			fRec18[l216] = 0.0f;
		}
		for (int l217 = 0; l217 < 3; l217 = l217 + 1) {
			fRec17[l217] = 0.0f;
		}
		for (int l218 = 0; l218 < 3; l218 = l218 + 1) {
			fRec16[l218] = 0.0f;
		}
		for (int l219 = 0; l219 < 3; l219 = l219 + 1) {
			fRec15[l219] = 0.0f;
		}
		for (int l220 = 0; l220 < 3; l220 = l220 + 1) {
			fRec14[l220] = 0.0f;
		}
		for (int l221 = 0; l221 < 3; l221 = l221 + 1) {
			fRec13[l221] = 0.0f;
		}
		for (int l222 = 0; l222 < 3; l222 = l222 + 1) {
			fRec12[l222] = 0.0f;
		}
		for (int l223 = 0; l223 < 3; l223 = l223 + 1) {
			fRec11[l223] = 0.0f;
		}
		for (int l224 = 0; l224 < 3; l224 = l224 + 1) {
			fRec10[l224] = 0.0f;
		}
		for (int l225 = 0; l225 < 3; l225 = l225 + 1) {
			fRec9[l225] = 0.0f;
		}
		for (int l226 = 0; l226 < 3; l226 = l226 + 1) {
			fRec8[l226] = 0.0f;
		}
		for (int l227 = 0; l227 < 3; l227 = l227 + 1) {
			fRec7[l227] = 0.0f;
		}
		for (int l228 = 0; l228 < 3; l228 = l228 + 1) {
			fRec6[l228] = 0.0f;
		}
		for (int l229 = 0; l229 < 3; l229 = l229 + 1) {
			fRec5[l229] = 0.0f;
		}
		for (int l230 = 0; l230 < 3; l230 = l230 + 1) {
			fRec4[l230] = 0.0f;
		}
		for (int l231 = 0; l231 < 2; l231 = l231 + 1) {
			fRec2[l231] = 0.0f;
		}
		for (int l232 = 0; l232 < 2; l232 = l232 + 1) {
			fRec227[l232] = 0.0f;
		}
		for (int l233 = 0; l233 < 3; l233 = l233 + 1) {
			fRec231[l233] = 0.0f;
		}
		for (int l234 = 0; l234 < 3; l234 = l234 + 1) {
			fRec230[l234] = 0.0f;
		}
		for (int l235 = 0; l235 < 3; l235 = l235 + 1) {
			fRec229[l235] = 0.0f;
		}
		for (int l236 = 0; l236 < 2; l236 = l236 + 1) {
			fRec228[l236] = 0.0f;
		}
		for (int l237 = 0; l237 < 3; l237 = l237 + 1) {
			fRec235[l237] = 0.0f;
		}
		for (int l238 = 0; l238 < 3; l238 = l238 + 1) {
			fRec234[l238] = 0.0f;
		}
		for (int l239 = 0; l239 < 3; l239 = l239 + 1) {
			fRec233[l239] = 0.0f;
		}
		for (int l240 = 0; l240 < 2; l240 = l240 + 1) {
			fRec232[l240] = 0.0f;
		}
		for (int l241 = 0; l241 < 3; l241 = l241 + 1) {
			fRec239[l241] = 0.0f;
		}
		for (int l242 = 0; l242 < 3; l242 = l242 + 1) {
			fRec238[l242] = 0.0f;
		}
		for (int l243 = 0; l243 < 3; l243 = l243 + 1) {
			fRec237[l243] = 0.0f;
		}
		for (int l244 = 0; l244 < 2; l244 = l244 + 1) {
			fRec236[l244] = 0.0f;
		}
		for (int l245 = 0; l245 < 3; l245 = l245 + 1) {
			fRec243[l245] = 0.0f;
		}
		for (int l246 = 0; l246 < 3; l246 = l246 + 1) {
			fRec242[l246] = 0.0f;
		}
		for (int l247 = 0; l247 < 3; l247 = l247 + 1) {
			fRec241[l247] = 0.0f;
		}
		for (int l248 = 0; l248 < 2; l248 = l248 + 1) {
			fRec240[l248] = 0.0f;
		}
		for (int l249 = 0; l249 < 3; l249 = l249 + 1) {
			fRec247[l249] = 0.0f;
		}
		for (int l250 = 0; l250 < 3; l250 = l250 + 1) {
			fRec246[l250] = 0.0f;
		}
		for (int l251 = 0; l251 < 3; l251 = l251 + 1) {
			fRec245[l251] = 0.0f;
		}
		for (int l252 = 0; l252 < 2; l252 = l252 + 1) {
			fRec244[l252] = 0.0f;
		}
		for (int l253 = 0; l253 < 3; l253 = l253 + 1) {
			fRec251[l253] = 0.0f;
		}
		for (int l254 = 0; l254 < 3; l254 = l254 + 1) {
			fRec250[l254] = 0.0f;
		}
		for (int l255 = 0; l255 < 3; l255 = l255 + 1) {
			fRec249[l255] = 0.0f;
		}
		for (int l256 = 0; l256 < 2; l256 = l256 + 1) {
			fRec248[l256] = 0.0f;
		}
		for (int l257 = 0; l257 < 3; l257 = l257 + 1) {
			fRec255[l257] = 0.0f;
		}
		for (int l258 = 0; l258 < 3; l258 = l258 + 1) {
			fRec254[l258] = 0.0f;
		}
		for (int l259 = 0; l259 < 3; l259 = l259 + 1) {
			fRec253[l259] = 0.0f;
		}
		for (int l260 = 0; l260 < 2; l260 = l260 + 1) {
			fRec252[l260] = 0.0f;
		}
		for (int l261 = 0; l261 < 3; l261 = l261 + 1) {
			fRec259[l261] = 0.0f;
		}
		for (int l262 = 0; l262 < 3; l262 = l262 + 1) {
			fRec258[l262] = 0.0f;
		}
		for (int l263 = 0; l263 < 3; l263 = l263 + 1) {
			fRec257[l263] = 0.0f;
		}
		for (int l264 = 0; l264 < 2; l264 = l264 + 1) {
			fRec256[l264] = 0.0f;
		}
		for (int l265 = 0; l265 < 3; l265 = l265 + 1) {
			fRec263[l265] = 0.0f;
		}
		for (int l266 = 0; l266 < 3; l266 = l266 + 1) {
			fRec262[l266] = 0.0f;
		}
		for (int l267 = 0; l267 < 3; l267 = l267 + 1) {
			fRec261[l267] = 0.0f;
		}
		for (int l268 = 0; l268 < 2; l268 = l268 + 1) {
			fRec260[l268] = 0.0f;
		}
		for (int l269 = 0; l269 < 3; l269 = l269 + 1) {
			fRec267[l269] = 0.0f;
		}
		for (int l270 = 0; l270 < 3; l270 = l270 + 1) {
			fRec266[l270] = 0.0f;
		}
		for (int l271 = 0; l271 < 3; l271 = l271 + 1) {
			fRec265[l271] = 0.0f;
		}
		for (int l272 = 0; l272 < 2; l272 = l272 + 1) {
			fRec264[l272] = 0.0f;
		}
		for (int l273 = 0; l273 < 3; l273 = l273 + 1) {
			fRec271[l273] = 0.0f;
		}
		for (int l274 = 0; l274 < 3; l274 = l274 + 1) {
			fRec270[l274] = 0.0f;
		}
		for (int l275 = 0; l275 < 3; l275 = l275 + 1) {
			fRec269[l275] = 0.0f;
		}
		for (int l276 = 0; l276 < 2; l276 = l276 + 1) {
			fRec268[l276] = 0.0f;
		}
		for (int l277 = 0; l277 < 3; l277 = l277 + 1) {
			fRec275[l277] = 0.0f;
		}
		for (int l278 = 0; l278 < 3; l278 = l278 + 1) {
			fRec274[l278] = 0.0f;
		}
		for (int l279 = 0; l279 < 3; l279 = l279 + 1) {
			fRec273[l279] = 0.0f;
		}
		for (int l280 = 0; l280 < 2; l280 = l280 + 1) {
			fRec272[l280] = 0.0f;
		}
		for (int l281 = 0; l281 < 3; l281 = l281 + 1) {
			fRec279[l281] = 0.0f;
		}
		for (int l282 = 0; l282 < 3; l282 = l282 + 1) {
			fRec278[l282] = 0.0f;
		}
		for (int l283 = 0; l283 < 3; l283 = l283 + 1) {
			fRec277[l283] = 0.0f;
		}
		for (int l284 = 0; l284 < 2; l284 = l284 + 1) {
			fRec276[l284] = 0.0f;
		}
		for (int l285 = 0; l285 < 3; l285 = l285 + 1) {
			fRec283[l285] = 0.0f;
		}
		for (int l286 = 0; l286 < 3; l286 = l286 + 1) {
			fRec282[l286] = 0.0f;
		}
		for (int l287 = 0; l287 < 3; l287 = l287 + 1) {
			fRec281[l287] = 0.0f;
		}
		for (int l288 = 0; l288 < 2; l288 = l288 + 1) {
			fRec280[l288] = 0.0f;
		}
		for (int l289 = 0; l289 < 3; l289 = l289 + 1) {
			fRec287[l289] = 0.0f;
		}
		for (int l290 = 0; l290 < 3; l290 = l290 + 1) {
			fRec286[l290] = 0.0f;
		}
		for (int l291 = 0; l291 < 3; l291 = l291 + 1) {
			fRec285[l291] = 0.0f;
		}
		for (int l292 = 0; l292 < 2; l292 = l292 + 1) {
			fRec284[l292] = 0.0f;
		}
		for (int l293 = 0; l293 < 3; l293 = l293 + 1) {
			fRec291[l293] = 0.0f;
		}
		for (int l294 = 0; l294 < 3; l294 = l294 + 1) {
			fRec290[l294] = 0.0f;
		}
		for (int l295 = 0; l295 < 3; l295 = l295 + 1) {
			fRec289[l295] = 0.0f;
		}
		for (int l296 = 0; l296 < 2; l296 = l296 + 1) {
			fRec288[l296] = 0.0f;
		}
		for (int l297 = 0; l297 < 3; l297 = l297 + 1) {
			fRec295[l297] = 0.0f;
		}
		for (int l298 = 0; l298 < 3; l298 = l298 + 1) {
			fRec294[l298] = 0.0f;
		}
		for (int l299 = 0; l299 < 3; l299 = l299 + 1) {
			fRec293[l299] = 0.0f;
		}
		for (int l300 = 0; l300 < 2; l300 = l300 + 1) {
			fRec292[l300] = 0.0f;
		}
		for (int l301 = 0; l301 < 3; l301 = l301 + 1) {
			fRec299[l301] = 0.0f;
		}
		for (int l302 = 0; l302 < 3; l302 = l302 + 1) {
			fRec298[l302] = 0.0f;
		}
		for (int l303 = 0; l303 < 3; l303 = l303 + 1) {
			fRec297[l303] = 0.0f;
		}
		for (int l304 = 0; l304 < 2; l304 = l304 + 1) {
			fRec296[l304] = 0.0f;
		}
		for (int l305 = 0; l305 < 2; l305 = l305 + 1) {
			fRec300[l305] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual mydsp* clone() {
		return new mydsp();
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("bazz- v1");
		ui_interface->declare(0, "0", "");
		ui_interface->declare(0, "tooltip", "See Faust's filters.lib for documentation and references");
		ui_interface->openHorizontalBox("CONSTANT-Q SPECTRUM ANALYZER (6E), 19 bands spanning    LP, 6 octaves below 10000 Hz, HP");
		ui_interface->declare(&fVbargraph0, "0", "");
		ui_interface->declare(&fVbargraph0, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph0, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9adb290", &fVbargraph0, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph1, "1", "");
		ui_interface->declare(&fVbargraph1, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph1, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9af19c0", &fVbargraph1, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph2, "2", "");
		ui_interface->declare(&fVbargraph2, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph2, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b06960", &fVbargraph2, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph3, "3", "");
		ui_interface->declare(&fVbargraph3, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph3, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b1b9f0", &fVbargraph3, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph4, "4", "");
		ui_interface->declare(&fVbargraph4, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph4, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b30b70", &fVbargraph4, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph5, "5", "");
		ui_interface->declare(&fVbargraph5, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph5, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b45de0", &fVbargraph5, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph6, "6", "");
		ui_interface->declare(&fVbargraph6, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph6, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b5b140", &fVbargraph6, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph7, "7", "");
		ui_interface->declare(&fVbargraph7, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph7, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b70590", &fVbargraph7, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph8, "8", "");
		ui_interface->declare(&fVbargraph8, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph8, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b85ad0", &fVbargraph8, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph9, "9", "");
		ui_interface->declare(&fVbargraph9, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph9, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9b9b100", &fVbargraph9, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph10, "10", "");
		ui_interface->declare(&fVbargraph10, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph10, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9bb0820", &fVbargraph10, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph11, "11", "");
		ui_interface->declare(&fVbargraph11, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph11, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9bc6030", &fVbargraph11, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph12, "12", "");
		ui_interface->declare(&fVbargraph12, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph12, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9bdb930", &fVbargraph12, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph13, "13", "");
		ui_interface->declare(&fVbargraph13, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph13, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9bf1320", &fVbargraph13, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph14, "14", "");
		ui_interface->declare(&fVbargraph14, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph14, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9c06e00", &fVbargraph14, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph15, "15", "");
		ui_interface->declare(&fVbargraph15, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph15, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9c1c9d0", &fVbargraph15, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph16, "16", "");
		ui_interface->declare(&fVbargraph16, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph16, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9c32690", &fVbargraph16, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph17, "17", "");
		ui_interface->declare(&fVbargraph17, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph17, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9c48440", &fVbargraph17, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fVbargraph18, "18", "");
		ui_interface->declare(&fVbargraph18, "tooltip", "Spectral Band Level in dB");
		ui_interface->declare(&fVbargraph18, "unit", "dB");
		ui_interface->addVerticalBargraph("0x7fc9e9c5e2e0", &fVbargraph18, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->closeBox();
		ui_interface->declare(&fHslider0, "0", "");
		ui_interface->declare(&fHslider0, "unit", "BPM");
		ui_interface->addHorizontalSlider("bazz-/v:Transport/BPM", &fHslider0, FAUSTFLOAT(138.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fCheckbox0, "0", "");
		ui_interface->declare(&fCheckbox0, "init", "1");
		ui_interface->addCheckButton("bazz-/v:Transport/Play", &fCheckbox0);
		ui_interface->declare(&fHbargraph0, "0", "");
		ui_interface->declare(&fHbargraph0, "style", "led");
		ui_interface->addHorizontalBargraph("bazz-/v:Transport/StepIdx", &fHbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f));
		ui_interface->declare(0, "0", "");
		ui_interface->declare(0, "1", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:Kick");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider311, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider312, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider313, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider314, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider315, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider316, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider317, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider318, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider319, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider320, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider321, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider322, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider323, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider324, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider325, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider326, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox104, "init", "1");
		ui_interface->declare(&fCheckbox104, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox104);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox88, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox88);
		ui_interface->declare(&fCheckbox89, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox89);
		ui_interface->declare(&fCheckbox90, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox90);
		ui_interface->declare(&fCheckbox91, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox91);
		ui_interface->declare(&fCheckbox92, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox92);
		ui_interface->declare(&fCheckbox93, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox93);
		ui_interface->declare(&fCheckbox94, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox94);
		ui_interface->declare(&fCheckbox95, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox95);
		ui_interface->declare(&fCheckbox96, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox96);
		ui_interface->declare(&fCheckbox97, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox97);
		ui_interface->declare(&fCheckbox98, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox98);
		ui_interface->declare(&fCheckbox99, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox99);
		ui_interface->declare(&fCheckbox100, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox100);
		ui_interface->declare(&fCheckbox101, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox101);
		ui_interface->declare(&fCheckbox102, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox102);
		ui_interface->declare(&fCheckbox103, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox103);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider293, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider294, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider295, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider296, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider297, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider298, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider299, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider300, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider301, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider302, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider303, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider304, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider305, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider306, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider307, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider308, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:HatClosed");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("Accent");
		ui_interface->addHorizontalSlider("Step  0", &fHslider249, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider250, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider251, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider252, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider253, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider254, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider255, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider256, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider257, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider258, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider259, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider260, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider261, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider262, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider263, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider264, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider267, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider268, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider269, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider270, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider271, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider272, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider273, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider274, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider275, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider276, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider277, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider278, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider279, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider280, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider281, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider282, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox87, "init", "1");
		ui_interface->declare(&fCheckbox87, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox87);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox71, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox71);
		ui_interface->declare(&fCheckbox72, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox72);
		ui_interface->declare(&fCheckbox73, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox73);
		ui_interface->declare(&fCheckbox74, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox74);
		ui_interface->declare(&fCheckbox75, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox75);
		ui_interface->declare(&fCheckbox76, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox76);
		ui_interface->declare(&fCheckbox77, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox77);
		ui_interface->declare(&fCheckbox78, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox78);
		ui_interface->declare(&fCheckbox79, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox79);
		ui_interface->declare(&fCheckbox80, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox80);
		ui_interface->declare(&fCheckbox81, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox81);
		ui_interface->declare(&fCheckbox82, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox82);
		ui_interface->declare(&fCheckbox83, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox83);
		ui_interface->declare(&fCheckbox84, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox84);
		ui_interface->declare(&fCheckbox85, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox85);
		ui_interface->declare(&fCheckbox86, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox86);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider233, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider234, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider235, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider236, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider237, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider238, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider239, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider240, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider241, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider242, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider243, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider244, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider245, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider246, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider247, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider248, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->declare(0, "2", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:HatOpen");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("Accent");
		ui_interface->addHorizontalSlider("Step  0", &fHslider194, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider195, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider196, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider197, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider198, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider199, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider200, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider201, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider202, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider203, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider204, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider205, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider206, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider207, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider208, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider209, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider211, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider212, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider213, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider214, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider215, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider216, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider217, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider218, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider219, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider220, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider221, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider222, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider223, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider224, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider225, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider226, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox70, "init", "1");
		ui_interface->declare(&fCheckbox70, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox70);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox54, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox54);
		ui_interface->declare(&fCheckbox55, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox55);
		ui_interface->declare(&fCheckbox56, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox56);
		ui_interface->declare(&fCheckbox57, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox57);
		ui_interface->declare(&fCheckbox58, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox58);
		ui_interface->declare(&fCheckbox59, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox59);
		ui_interface->declare(&fCheckbox60, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox60);
		ui_interface->declare(&fCheckbox61, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox61);
		ui_interface->declare(&fCheckbox62, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox62);
		ui_interface->declare(&fCheckbox63, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox63);
		ui_interface->declare(&fCheckbox64, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox64);
		ui_interface->declare(&fCheckbox65, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox65);
		ui_interface->declare(&fCheckbox66, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox66);
		ui_interface->declare(&fCheckbox67, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox67);
		ui_interface->declare(&fCheckbox68, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox68);
		ui_interface->declare(&fCheckbox69, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox69);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider178, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider179, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider180, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider181, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider182, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider183, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider184, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider185, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider186, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider187, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider188, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider189, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider190, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider191, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider192, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider193, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->declare(0, "3", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:Bubble");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("Accent");
		ui_interface->addHorizontalSlider("Step  0", &fHslider141, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider142, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider143, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider144, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider145, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider146, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider147, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider148, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider149, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider150, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider151, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider152, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider153, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider154, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider155, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider156, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider158, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider159, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider160, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider161, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider162, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider163, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider164, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider165, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider166, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider167, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider168, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider169, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider170, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider171, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider172, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider173, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox52, "init", "1");
		ui_interface->declare(&fCheckbox52, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox52);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox36, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox36);
		ui_interface->declare(&fCheckbox37, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox37);
		ui_interface->declare(&fCheckbox38, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox38);
		ui_interface->declare(&fCheckbox39, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox39);
		ui_interface->declare(&fCheckbox40, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox40);
		ui_interface->declare(&fCheckbox41, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox41);
		ui_interface->declare(&fCheckbox42, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox42);
		ui_interface->declare(&fCheckbox43, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox43);
		ui_interface->declare(&fCheckbox44, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox44);
		ui_interface->declare(&fCheckbox45, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox45);
		ui_interface->declare(&fCheckbox46, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox46);
		ui_interface->declare(&fCheckbox47, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox47);
		ui_interface->declare(&fCheckbox48, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox48);
		ui_interface->declare(&fCheckbox49, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox49);
		ui_interface->declare(&fCheckbox50, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox50);
		ui_interface->declare(&fCheckbox51, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox51);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider125, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider126, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider127, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider128, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider129, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider130, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider131, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider132, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider133, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider134, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider135, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider136, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider137, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider138, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider139, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider140, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->declare(0, "4", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:Cricket");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("Accent");
		ui_interface->addHorizontalSlider("Step  0", &fHslider83, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider84, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider85, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider86, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider87, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider88, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider89, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider90, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider91, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider92, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider93, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider94, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider95, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider96, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider97, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider98, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider102, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider103, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider104, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider105, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider106, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider107, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider108, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider109, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider110, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider111, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider112, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider113, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider114, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider115, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider116, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider117, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox34, "init", "1");
		ui_interface->declare(&fCheckbox34, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox34);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox18, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox18);
		ui_interface->declare(&fCheckbox19, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox19);
		ui_interface->declare(&fCheckbox20, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox20);
		ui_interface->declare(&fCheckbox21, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox21);
		ui_interface->declare(&fCheckbox22, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox22);
		ui_interface->declare(&fCheckbox23, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox23);
		ui_interface->declare(&fCheckbox24, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox24);
		ui_interface->declare(&fCheckbox25, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox25);
		ui_interface->declare(&fCheckbox26, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox26);
		ui_interface->declare(&fCheckbox27, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox27);
		ui_interface->declare(&fCheckbox28, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox28);
		ui_interface->declare(&fCheckbox29, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox29);
		ui_interface->declare(&fCheckbox30, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox30);
		ui_interface->declare(&fCheckbox31, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox31);
		ui_interface->declare(&fCheckbox32, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox32);
		ui_interface->declare(&fCheckbox33, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox33);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider67, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider68, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider69, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider70, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider71, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider72, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider73, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider74, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider75, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider76, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider77, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider78, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider79, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider80, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider81, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider82, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->declare(0, "5", "");
		ui_interface->openVerticalBox("bazz-/v:Sequencer/v:Bird");
		ui_interface->openHorizontalBox("Track");
		ui_interface->openHorizontalBox("Accent");
		ui_interface->addHorizontalSlider("Step  0", &fHslider27, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider28, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider29, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider30, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider31, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider32, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider33, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider34, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider35, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider36, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider37, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider38, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider39, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider40, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider41, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider42, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("CV");
		ui_interface->addHorizontalSlider("Step  0", &fHslider45, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider46, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider47, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider48, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider49, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider50, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider51, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider52, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider53, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider54, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider55, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider56, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider57, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider58, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider59, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider60, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(&fCheckbox17, "init", "1");
		ui_interface->declare(&fCheckbox17, "style", "button");
		ui_interface->addCheckButton("Enable", &fCheckbox17);
		ui_interface->openHorizontalBox("Gate");
		ui_interface->declare(&fCheckbox1, "style", "button");
		ui_interface->addCheckButton("Step  0", &fCheckbox1);
		ui_interface->declare(&fCheckbox2, "style", "button");
		ui_interface->addCheckButton("Step  1", &fCheckbox2);
		ui_interface->declare(&fCheckbox3, "style", "button");
		ui_interface->addCheckButton("Step  2", &fCheckbox3);
		ui_interface->declare(&fCheckbox4, "style", "button");
		ui_interface->addCheckButton("Step  3", &fCheckbox4);
		ui_interface->declare(&fCheckbox5, "style", "button");
		ui_interface->addCheckButton("Step  4", &fCheckbox5);
		ui_interface->declare(&fCheckbox6, "style", "button");
		ui_interface->addCheckButton("Step  5", &fCheckbox6);
		ui_interface->declare(&fCheckbox7, "style", "button");
		ui_interface->addCheckButton("Step  6", &fCheckbox7);
		ui_interface->declare(&fCheckbox8, "style", "button");
		ui_interface->addCheckButton("Step  7", &fCheckbox8);
		ui_interface->declare(&fCheckbox9, "style", "button");
		ui_interface->addCheckButton("Step  8", &fCheckbox9);
		ui_interface->declare(&fCheckbox10, "style", "button");
		ui_interface->addCheckButton("Step  9", &fCheckbox10);
		ui_interface->declare(&fCheckbox11, "style", "button");
		ui_interface->addCheckButton("Step 10", &fCheckbox11);
		ui_interface->declare(&fCheckbox12, "style", "button");
		ui_interface->addCheckButton("Step 11", &fCheckbox12);
		ui_interface->declare(&fCheckbox13, "style", "button");
		ui_interface->addCheckButton("Step 12", &fCheckbox13);
		ui_interface->declare(&fCheckbox14, "style", "button");
		ui_interface->addCheckButton("Step 13", &fCheckbox14);
		ui_interface->declare(&fCheckbox15, "style", "button");
		ui_interface->addCheckButton("Step 14", &fCheckbox15);
		ui_interface->declare(&fCheckbox16, "style", "button");
		ui_interface->addCheckButton("Step 15", &fCheckbox16);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Velocity");
		ui_interface->addHorizontalSlider("Step  0", &fHslider11, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  1", &fHslider12, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  2", &fHslider13, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  3", &fHslider14, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  4", &fHslider15, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  5", &fHslider16, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  6", &fHslider17, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  7", &fHslider18, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  8", &fHslider19, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step  9", &fHslider20, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 10", &fHslider21, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 11", &fHslider22, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 12", &fHslider23, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 13", &fHslider24, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 14", &fHslider25, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("Step 15", &fHslider26, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "0", "");
		ui_interface->declare(0, "2", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:Kick");
		ui_interface->openHorizontalBox("Synth");
		ui_interface->addHorizontalSlider("clickAmt", &fHslider309, FAUSTFLOAT(0.14f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvDecayAmt", &fHslider332, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvPitchAmt", &fHslider310, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider329, "unit", "ms");
		ui_interface->addHorizontalSlider("decayMs", &fHslider329, FAUSTFLOAT(2.8e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("drive", &fHslider292, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.8f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider330, "unit", "ms");
		ui_interface->addHorizontalSlider("dropMs", &fHslider330, FAUSTFLOAT(7e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider327, "unit", "Hz");
		ui_interface->addHorizontalSlider("f0", &fHslider327, FAUSTFLOAT(52.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider331, "unit", "Hz");
		ui_interface->addHorizontalSlider("fStart", &fHslider331, FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("punchAmt", &fHslider328, FAUSTFLOAT(0.48f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider291, "unit", "Hz");
		ui_interface->addHorizontalSlider("toneLP", &fHslider291, FAUSTFLOAT(1e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->declare(0, "2", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:HatClosed");
		ui_interface->openHorizontalBox("Synth");
		ui_interface->declare(&fHslider283, "Hz", "");
		ui_interface->addHorizontalSlider("HP", &fHslider283, FAUSTFLOAT(7.6e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider265, "Hz", "");
		ui_interface->addHorizontalSlider("LP", &fHslider265, FAUSTFLOAT(1.45e+04f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("cvDecAmt", &fHslider284, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvHPAmt", &fHslider266, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider285, "s", "");
		ui_interface->addHorizontalSlider("decay", &fHslider285, FAUSTFLOAT(0.045f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("drive", &fHslider287, FAUSTFLOAT(2.8f), FAUSTFLOAT(0.8f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("grit", &fHslider286, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("level", &fHslider289, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "2", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:HatOpen");
		ui_interface->openHorizontalBox("Synth");
		ui_interface->declare(&fHslider227, "Hz", "");
		ui_interface->addHorizontalSlider("HP", &fHslider227, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider177, "Hz", "");
		ui_interface->addHorizontalSlider("LP", &fHslider177, FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("cvDecAmt", &fHslider229, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvHPAmt", &fHslider210, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider230, "s", "");
		ui_interface->addHorizontalSlider("decay", &fHslider230, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("drive", &fHslider228, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.8f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("level", &fHslider232, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "2", "");
		ui_interface->declare(0, "3", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:Bubble");
		ui_interface->declare(0, "2", "");
		ui_interface->openHorizontalBox("v:SYNTH");
		ui_interface->declare(&fVslider4, "scale", "log");
		ui_interface->declare(&fVslider4, "style", "knob");
		ui_interface->declare(&fVslider4, "unit", "Hz");
		ui_interface->addVerticalSlider("HP", &fVslider4, FAUSTFLOAT(64.7f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fVslider3, "scale", "log");
		ui_interface->declare(&fVslider3, "style", "knob");
		ui_interface->declare(&fVslider3, "unit", "Hz");
		ui_interface->addVerticalSlider("LP", &fVslider3, FAUSTFLOAT(1575.4f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("cvDecayAmt", &fHslider157, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvPitchAmt", &fHslider174, FAUSTFLOAT(0.33f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fVslider5, "style", "knob");
		ui_interface->addVerticalSlider("dampMul", &fVslider5, FAUSTFLOAT(0.475f), FAUSTFLOAT(0.2f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fVslider13, "style", "knob");
		ui_interface->addVerticalSlider("drive", &fVslider13, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fVslider11, "style", "knob");
		ui_interface->addVerticalSlider("eta", &fVslider11, FAUSTFLOAT(0.146f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider175, "scale", "log");
		ui_interface->declare(&fHslider175, "style", "knob");
		ui_interface->declare(&fHslider175, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider175, FAUSTFLOAT(432.0f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider14, "style", "knob");
		ui_interface->addVerticalSlider("gain", &fVslider14, FAUSTFLOAT(0.324f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fVslider6, "scale", "log");
		ui_interface->declare(&fVslider6, "style", "knob");
		ui_interface->declare(&fVslider6, "unit", "s");
		ui_interface->addVerticalSlider("plinkDecay", &fVslider6, FAUSTFLOAT(0.016f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fVslider7, "style", "knob");
		ui_interface->declare(&fVslider7, "unit", "semitones");
		ui_interface->addVerticalSlider("plinkSemi", &fVslider7, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider12, "style", "knob");
		ui_interface->addVerticalSlider("smooth", &fVslider12, FAUSTFLOAT(0.99f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.999f), FAUSTFLOAT(0.0001f));
		ui_interface->closeBox();
		ui_interface->declare(0, "3", "");
		ui_interface->openHorizontalBox("v:LFO");
		ui_interface->declare(&fVslider10, "style", "knob");
		ui_interface->addVerticalSlider("Depth", &fVslider10, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fCheckbox53, "init", "0");
		ui_interface->addCheckButton("Enable", &fCheckbox53);
		ui_interface->declare(&fVslider8, "style", "knob");
		ui_interface->declare(&fVslider8, "unit", "cycle");
		ui_interface->addVerticalSlider("Phase", &fVslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fVslider9, "scale", "log");
		ui_interface->declare(&fVslider9, "style", "knob");
		ui_interface->declare(&fVslider9, "unit", "Hz");
		ui_interface->addVerticalSlider("Rate", &fVslider9, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry1, "style", "menu{'Sine':0;'Tri':1;'Saw':2;'Square':3}");
		ui_interface->addNumEntry("Wave", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "2", "");
		ui_interface->declare(0, "4", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:Cricket");
		ui_interface->declare(0, "2", "");
		ui_interface->openHorizontalBox("v:SYNTH");
		ui_interface->declare(&fHslider100, "scale", "log");
		ui_interface->declare(&fHslider100, "style", "knob");
		ui_interface->declare(&fHslider100, "unit", "Hz");
		ui_interface->addHorizontalSlider("HP", &fHslider100, FAUSTFLOAT(8e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider99, "scale", "log");
		ui_interface->declare(&fHslider99, "style", "knob");
		ui_interface->declare(&fHslider99, "unit", "Hz");
		ui_interface->addHorizontalSlider("LP", &fHslider99, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("cvDecayAmt", &fHslider120, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvPitchAmt", &fHslider101, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider121, "unit", "ms");
		ui_interface->addHorizontalSlider("decayMs", &fHslider121, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider122, "style", "knob");
		ui_interface->addHorizontalSlider("drive", &fHslider122, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider119, "scale", "log");
		ui_interface->declare(&fHslider119, "style", "knob");
		ui_interface->declare(&fHslider119, "unit", "Hz");
		ui_interface->addHorizontalSlider("f1", &fHslider119, FAUSTFLOAT(5134.0f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider118, "scale", "log");
		ui_interface->declare(&fHslider118, "style", "knob");
		ui_interface->declare(&fHslider118, "unit", "Hz");
		ui_interface->addHorizontalSlider("f2", &fHslider118, FAUSTFLOAT(12342.0f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider124, "style", "knob");
		ui_interface->addHorizontalSlider("gain", &fHslider124, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->declare(0, "3", "");
		ui_interface->openHorizontalBox("v:LFO");
		ui_interface->declare(&fVslider2, "style", "knob");
		ui_interface->addVerticalSlider("Depth", &fVslider2, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fCheckbox35, "init", "0");
		ui_interface->addCheckButton("Enable", &fCheckbox35);
		ui_interface->declare(&fVslider0, "style", "knob");
		ui_interface->declare(&fVslider0, "unit", "cycle");
		ui_interface->addVerticalSlider("Phase", &fVslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fVslider1, "scale", "log");
		ui_interface->declare(&fVslider1, "style", "knob");
		ui_interface->declare(&fVslider1, "unit", "Hz");
		ui_interface->addVerticalSlider("Rate", &fVslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry0, "style", "menu{'Sine':0;'Tri':1;'Saw':2;'Square':3}");
		ui_interface->addNumEntry("Wave", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "2", "");
		ui_interface->declare(0, "5", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:Bird");
		ui_interface->openHorizontalBox("Synth");
		ui_interface->declare(&fHslider10, "unit", "Hz");
		ui_interface->addHorizontalSlider("HP", &fHslider10, FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider9, "unit", "Hz");
		ui_interface->addHorizontalSlider("LP", &fHslider9, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("beta", &fHslider61, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("cvBetaAmt", &fHslider44, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("cvPitchAmt", &fHslider62, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider64, "s", "");
		ui_interface->addHorizontalSlider("decay", &fHslider64, FAUSTFLOAT(0.26f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("drive", &fHslider65, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider63, "unit", "Hz");
		ui_interface->addHorizontalSlider("fc", &fHslider63, FAUSTFLOAT(2.1e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider43, "unit", "Hz");
		ui_interface->addHorizontalSlider("fm", &fHslider43, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "2", "");
		ui_interface->declare(0, "6", "");
		ui_interface->openVerticalBox("bazz-/v:Instruments/v:Vocal");
		ui_interface->openHorizontalBox("Synth");
		ui_interface->addHorizontalSlider("gain", &fHslider7, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "Hz", "");
		ui_interface->addHorizontalSlider("vibRate", &fHslider3, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->declare(&fHslider6, "2", "");
		ui_interface->declare(&fHslider6, "6", "");
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("bazz-/v:Instruments/v:Vocal/h:Performance/KeyFreq", &fHslider6, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fButton0, "2", "");
		ui_interface->declare(&fButton0, "6", "");
		ui_interface->addButton("bazz-/v:Instruments/v:Vocal/h:Performance/KeyGate", &fButton0);
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "6", "");
		ui_interface->addHorizontalSlider("bazz-/v:Instruments/v:Vocal/h:Performance/Vibrato", &fHslider4, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "6", "");
		ui_interface->addHorizontalSlider("bazz-/v:Instruments/v:Vocal/h:Performance/Vowel", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("bazz-/v:Instruments/v:Vocal/h:Performance/X", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->declare(&fHslider66, "3", "");
		ui_interface->declare(&fHslider66, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/Bird", &fHslider66, FAUSTFLOAT(-8.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider176, "3", "");
		ui_interface->declare(&fHslider176, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/Bubble", &fHslider176, FAUSTFLOAT(-7.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider123, "3", "");
		ui_interface->declare(&fHslider123, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/Cricket", &fHslider123, FAUSTFLOAT(-9.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider288, "3", "");
		ui_interface->declare(&fHslider288, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/HatClosed", &fHslider288, FAUSTFLOAT(-8.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider231, "3", "");
		ui_interface->declare(&fHslider231, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/HatOpen", &fHslider231, FAUSTFLOAT(-1e+01f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider290, "3", "");
		ui_interface->declare(&fHslider290, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/Kick", &fHslider290, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider8, "3", "");
		ui_interface->declare(&fHslider8, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Mixer/Vocal", &fHslider8, FAUSTFLOAT(-1e+01f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider333, "4", "");
		ui_interface->addHorizontalSlider("bazz-/v:Master/Drive", &fHslider333, FAUSTFLOAT(1.15f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider334, "4", "");
		ui_interface->declare(&fHslider334, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Master/Headroom", &fHslider334, FAUSTFLOAT(-12.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider336, "4", "");
		ui_interface->addHorizontalSlider("bazz-/v:Master/Output", &fHslider336, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fCheckbox105, "5", "");
		ui_interface->declare(&fCheckbox105, "init", "1");
		ui_interface->addCheckButton("bazz-/v:Analyzer/Enable", &fCheckbox105);
		ui_interface->declare(&fHslider335, "5", "");
		ui_interface->declare(&fHslider335, "dB", "");
		ui_interface->addHorizontalSlider("bazz-/v:Analyzer/Offset", &fHslider335, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "s", "");
		ui_interface->addHorizontalSlider("bazz-/v:Analyzer/WindowTau", &fHslider1, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = fConst3 * float(fCheckbox0);
		float fSlow2 = fConst1 * float(fHslider1);
		float fSlow3 = fConst1 * float(fHslider2);
		float fSlow4 = fConst1 * float(fHslider3);
		float fSlow5 = fConst1 * float(fHslider4);
		float fSlow6 = fConst1 * float(fHslider5);
		float fSlow7 = fConst1 * float(fHslider6);
		float fSlow8 = fConst1 * float(fHslider7);
		float fSlow9 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider8));
		float fSlow10 = fConst1 * float(fButton0);
		float fSlow11 = fConst1 * float(fHslider9);
		float fSlow12 = fConst1 * float(fHslider10);
		float fSlow13 = float(fCheckbox1);
		float fSlow14 = float(fCheckbox2);
		float fSlow15 = float(fCheckbox3);
		float fSlow16 = float(fCheckbox4);
		float fSlow17 = float(fCheckbox5);
		float fSlow18 = float(fCheckbox6);
		float fSlow19 = float(fCheckbox7);
		float fSlow20 = float(fCheckbox8);
		float fSlow21 = float(fCheckbox9);
		float fSlow22 = float(fCheckbox10);
		float fSlow23 = float(fCheckbox11);
		float fSlow24 = float(fCheckbox12);
		float fSlow25 = float(fCheckbox13);
		float fSlow26 = float(fCheckbox14);
		float fSlow27 = float(fCheckbox15);
		float fSlow28 = float(fCheckbox16);
		float fSlow29 = float(fCheckbox17);
		float fSlow30 = float(fHslider11);
		float fSlow31 = float(fHslider12);
		float fSlow32 = float(fHslider13);
		float fSlow33 = float(fHslider14);
		float fSlow34 = float(fHslider15);
		float fSlow35 = float(fHslider16);
		float fSlow36 = float(fHslider17);
		float fSlow37 = float(fHslider18);
		float fSlow38 = float(fHslider19);
		float fSlow39 = float(fHslider20);
		float fSlow40 = float(fHslider21);
		float fSlow41 = float(fHslider22);
		float fSlow42 = float(fHslider23);
		float fSlow43 = float(fHslider24);
		float fSlow44 = float(fHslider25);
		float fSlow45 = float(fHslider26);
		float fSlow46 = float(fHslider27);
		float fSlow47 = float(fHslider28);
		float fSlow48 = float(fHslider29);
		float fSlow49 = float(fHslider30);
		float fSlow50 = float(fHslider31);
		float fSlow51 = float(fHslider32);
		float fSlow52 = float(fHslider33);
		float fSlow53 = float(fHslider34);
		float fSlow54 = float(fHslider35);
		float fSlow55 = float(fHslider36);
		float fSlow56 = float(fHslider37);
		float fSlow57 = float(fHslider38);
		float fSlow58 = float(fHslider39);
		float fSlow59 = float(fHslider40);
		float fSlow60 = float(fHslider41);
		float fSlow61 = float(fHslider42);
		float fSlow62 = fConst1 * float(fHslider43);
		float fSlow63 = fConst1 * float(fHslider44);
		float fSlow64 = float(fHslider45);
		float fSlow65 = float(fHslider46);
		float fSlow66 = float(fHslider47);
		float fSlow67 = float(fHslider48);
		float fSlow68 = float(fHslider49);
		float fSlow69 = float(fHslider50);
		float fSlow70 = float(fHslider51);
		float fSlow71 = float(fHslider52);
		float fSlow72 = float(fHslider53);
		float fSlow73 = float(fHslider54);
		float fSlow74 = float(fHslider55);
		float fSlow75 = float(fHslider56);
		float fSlow76 = float(fHslider57);
		float fSlow77 = float(fHslider58);
		float fSlow78 = float(fHslider59);
		float fSlow79 = float(fHslider60);
		float fSlow80 = fConst1 * float(fHslider61);
		float fSlow81 = fConst1 * float(fHslider62);
		float fSlow82 = fConst1 * float(fHslider63);
		float fSlow83 = fConst1 * float(fHslider64);
		float fSlow84 = fConst1 * float(fHslider65);
		float fSlow85 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider66));
		float fSlow86 = float(fCheckbox18);
		float fSlow87 = float(fCheckbox19);
		float fSlow88 = float(fCheckbox20);
		float fSlow89 = float(fCheckbox21);
		float fSlow90 = float(fCheckbox22);
		float fSlow91 = float(fCheckbox23);
		float fSlow92 = float(fCheckbox24);
		float fSlow93 = float(fCheckbox25);
		float fSlow94 = float(fCheckbox26);
		float fSlow95 = float(fCheckbox27);
		float fSlow96 = float(fCheckbox28);
		float fSlow97 = float(fCheckbox29);
		float fSlow98 = float(fCheckbox30);
		float fSlow99 = float(fCheckbox31);
		float fSlow100 = float(fCheckbox32);
		float fSlow101 = float(fCheckbox33);
		float fSlow102 = float(fCheckbox34);
		float fSlow103 = float(fHslider67);
		float fSlow104 = float(fHslider68);
		float fSlow105 = float(fHslider69);
		float fSlow106 = float(fHslider70);
		float fSlow107 = float(fHslider71);
		float fSlow108 = float(fHslider72);
		float fSlow109 = float(fHslider73);
		float fSlow110 = float(fHslider74);
		float fSlow111 = float(fHslider75);
		float fSlow112 = float(fHslider76);
		float fSlow113 = float(fHslider77);
		float fSlow114 = float(fHslider78);
		float fSlow115 = float(fHslider79);
		float fSlow116 = float(fHslider80);
		float fSlow117 = float(fHslider81);
		float fSlow118 = float(fHslider82);
		float fSlow119 = float(fHslider83);
		float fSlow120 = float(fHslider84);
		float fSlow121 = float(fHslider85);
		float fSlow122 = float(fHslider86);
		float fSlow123 = float(fHslider87);
		float fSlow124 = float(fHslider88);
		float fSlow125 = float(fHslider89);
		float fSlow126 = float(fHslider90);
		float fSlow127 = float(fHslider91);
		float fSlow128 = float(fHslider92);
		float fSlow129 = float(fHslider93);
		float fSlow130 = float(fHslider94);
		float fSlow131 = float(fHslider95);
		float fSlow132 = float(fHslider96);
		float fSlow133 = float(fHslider97);
		float fSlow134 = float(fHslider98);
		float fSlow135 = fConst1 * float(fHslider99);
		float fSlow136 = fConst1 * float(fHslider100);
		float fSlow137 = fConst1 * float(fVslider0);
		float fSlow138 = fConst1 * float(fVslider1);
		int iSlow139 = int(float(fEntry0));
		float fSlow140 = float(iSlow139 == 3);
		float fSlow141 = float(iSlow139 == 2);
		float fSlow142 = float(iSlow139 == 1);
		float fSlow143 = float(iSlow139 == 0);
		float fSlow144 = fConst1 * float(fVslider2);
		float fSlow145 = float(fCheckbox35);
		float fSlow146 = fConst1 * float(fHslider101);
		float fSlow147 = float(fHslider102);
		float fSlow148 = float(fHslider103);
		float fSlow149 = float(fHslider104);
		float fSlow150 = float(fHslider105);
		float fSlow151 = float(fHslider106);
		float fSlow152 = float(fHslider107);
		float fSlow153 = float(fHslider108);
		float fSlow154 = float(fHslider109);
		float fSlow155 = float(fHslider110);
		float fSlow156 = float(fHslider111);
		float fSlow157 = float(fHslider112);
		float fSlow158 = float(fHslider113);
		float fSlow159 = float(fHslider114);
		float fSlow160 = float(fHslider115);
		float fSlow161 = float(fHslider116);
		float fSlow162 = float(fHslider117);
		float fSlow163 = fConst1 * float(fHslider118);
		float fSlow164 = fConst1 * float(fHslider119);
		float fSlow165 = fConst1 * float(fHslider120);
		float fSlow166 = fConst1 * float(fHslider121);
		float fSlow167 = fConst1 * float(fHslider122);
		float fSlow168 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider123));
		float fSlow169 = float(fHslider124);
		float fSlow170 = float(fCheckbox36);
		float fSlow171 = float(fCheckbox37);
		float fSlow172 = float(fCheckbox38);
		float fSlow173 = float(fCheckbox39);
		float fSlow174 = float(fCheckbox40);
		float fSlow175 = float(fCheckbox41);
		float fSlow176 = float(fCheckbox42);
		float fSlow177 = float(fCheckbox43);
		float fSlow178 = float(fCheckbox44);
		float fSlow179 = float(fCheckbox45);
		float fSlow180 = float(fCheckbox46);
		float fSlow181 = float(fCheckbox47);
		float fSlow182 = float(fCheckbox48);
		float fSlow183 = float(fCheckbox49);
		float fSlow184 = float(fCheckbox50);
		float fSlow185 = float(fCheckbox51);
		float fSlow186 = float(fCheckbox52);
		float fSlow187 = float(fHslider125);
		float fSlow188 = float(fHslider126);
		float fSlow189 = float(fHslider127);
		float fSlow190 = float(fHslider128);
		float fSlow191 = float(fHslider129);
		float fSlow192 = float(fHslider130);
		float fSlow193 = float(fHslider131);
		float fSlow194 = float(fHslider132);
		float fSlow195 = float(fHslider133);
		float fSlow196 = float(fHslider134);
		float fSlow197 = float(fHslider135);
		float fSlow198 = float(fHslider136);
		float fSlow199 = float(fHslider137);
		float fSlow200 = float(fHslider138);
		float fSlow201 = float(fHslider139);
		float fSlow202 = float(fHslider140);
		float fSlow203 = float(fHslider141);
		float fSlow204 = float(fHslider142);
		float fSlow205 = float(fHslider143);
		float fSlow206 = float(fHslider144);
		float fSlow207 = float(fHslider145);
		float fSlow208 = float(fHslider146);
		float fSlow209 = float(fHslider147);
		float fSlow210 = float(fHslider148);
		float fSlow211 = float(fHslider149);
		float fSlow212 = float(fHslider150);
		float fSlow213 = float(fHslider151);
		float fSlow214 = float(fHslider152);
		float fSlow215 = float(fHslider153);
		float fSlow216 = float(fHslider154);
		float fSlow217 = float(fHslider155);
		float fSlow218 = float(fHslider156);
		float fSlow219 = fConst1 * float(fVslider3);
		float fSlow220 = fConst1 * float(fVslider4);
		float fSlow221 = fConst1 * float(fHslider157);
		float fSlow222 = float(fHslider158);
		float fSlow223 = float(fHslider159);
		float fSlow224 = float(fHslider160);
		float fSlow225 = float(fHslider161);
		float fSlow226 = float(fHslider162);
		float fSlow227 = float(fHslider163);
		float fSlow228 = float(fHslider164);
		float fSlow229 = float(fHslider165);
		float fSlow230 = float(fHslider166);
		float fSlow231 = float(fHslider167);
		float fSlow232 = float(fHslider168);
		float fSlow233 = float(fHslider169);
		float fSlow234 = float(fHslider170);
		float fSlow235 = float(fHslider171);
		float fSlow236 = float(fHslider172);
		float fSlow237 = float(fHslider173);
		float fSlow238 = fConst1 * float(fVslider5);
		float fSlow239 = fConst1 * float(fVslider6);
		float fSlow240 = fConst1 * float(fVslider7);
		float fSlow241 = fConst1 * float(fHslider174);
		float fSlow242 = fConst1 * float(fVslider8);
		float fSlow243 = fConst1 * float(fVslider9);
		int iSlow244 = int(float(fEntry1));
		float fSlow245 = float(iSlow244 == 3);
		float fSlow246 = float(iSlow244 == 2);
		float fSlow247 = float(iSlow244 == 1);
		float fSlow248 = float(iSlow244 == 0);
		float fSlow249 = fConst1 * float(fVslider10);
		float fSlow250 = float(fCheckbox53);
		float fSlow251 = fConst1 * float(fHslider175);
		float fSlow252 = fConst1 * float(fVslider11);
		float fSlow253 = fConst1 * float(fVslider12);
		float fSlow254 = fConst1 * float(fVslider13);
		float fSlow255 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider176));
		float fSlow256 = float(fVslider14);
		float fSlow257 = fConst1 * float(fHslider177);
		float fSlow258 = float(fCheckbox54);
		float fSlow259 = float(fCheckbox55);
		float fSlow260 = float(fCheckbox56);
		float fSlow261 = float(fCheckbox57);
		float fSlow262 = float(fCheckbox58);
		float fSlow263 = float(fCheckbox59);
		float fSlow264 = float(fCheckbox60);
		float fSlow265 = float(fCheckbox61);
		float fSlow266 = float(fCheckbox62);
		float fSlow267 = float(fCheckbox63);
		float fSlow268 = float(fCheckbox64);
		float fSlow269 = float(fCheckbox65);
		float fSlow270 = float(fCheckbox66);
		float fSlow271 = float(fCheckbox67);
		float fSlow272 = float(fCheckbox68);
		float fSlow273 = float(fCheckbox69);
		float fSlow274 = float(fCheckbox70);
		float fSlow275 = float(fHslider178);
		float fSlow276 = float(fHslider179);
		float fSlow277 = float(fHslider180);
		float fSlow278 = float(fHslider181);
		float fSlow279 = float(fHslider182);
		float fSlow280 = float(fHslider183);
		float fSlow281 = float(fHslider184);
		float fSlow282 = float(fHslider185);
		float fSlow283 = float(fHslider186);
		float fSlow284 = float(fHslider187);
		float fSlow285 = float(fHslider188);
		float fSlow286 = float(fHslider189);
		float fSlow287 = float(fHslider190);
		float fSlow288 = float(fHslider191);
		float fSlow289 = float(fHslider192);
		float fSlow290 = float(fHslider193);
		float fSlow291 = float(fHslider194);
		float fSlow292 = float(fHslider195);
		float fSlow293 = float(fHslider196);
		float fSlow294 = float(fHslider197);
		float fSlow295 = float(fHslider198);
		float fSlow296 = float(fHslider199);
		float fSlow297 = float(fHslider200);
		float fSlow298 = float(fHslider201);
		float fSlow299 = float(fHslider202);
		float fSlow300 = float(fHslider203);
		float fSlow301 = float(fHslider204);
		float fSlow302 = float(fHslider205);
		float fSlow303 = float(fHslider206);
		float fSlow304 = float(fHslider207);
		float fSlow305 = float(fHslider208);
		float fSlow306 = float(fHslider209);
		float fSlow307 = fConst1 * float(fHslider210);
		float fSlow308 = float(fHslider211);
		float fSlow309 = float(fHslider212);
		float fSlow310 = float(fHslider213);
		float fSlow311 = float(fHslider214);
		float fSlow312 = float(fHslider215);
		float fSlow313 = float(fHslider216);
		float fSlow314 = float(fHslider217);
		float fSlow315 = float(fHslider218);
		float fSlow316 = float(fHslider219);
		float fSlow317 = float(fHslider220);
		float fSlow318 = float(fHslider221);
		float fSlow319 = float(fHslider222);
		float fSlow320 = float(fHslider223);
		float fSlow321 = float(fHslider224);
		float fSlow322 = float(fHslider225);
		float fSlow323 = float(fHslider226);
		float fSlow324 = fConst1 * float(fHslider227);
		float fSlow325 = fConst1 * float(fHslider228);
		float fSlow326 = float(fCheckbox71);
		float fSlow327 = float(fCheckbox72);
		float fSlow328 = float(fCheckbox73);
		float fSlow329 = float(fCheckbox74);
		float fSlow330 = float(fCheckbox75);
		float fSlow331 = float(fCheckbox76);
		float fSlow332 = float(fCheckbox77);
		float fSlow333 = float(fCheckbox78);
		float fSlow334 = float(fCheckbox79);
		float fSlow335 = float(fCheckbox80);
		float fSlow336 = float(fCheckbox81);
		float fSlow337 = float(fCheckbox82);
		float fSlow338 = float(fCheckbox83);
		float fSlow339 = float(fCheckbox84);
		float fSlow340 = float(fCheckbox85);
		float fSlow341 = float(fCheckbox86);
		float fSlow342 = float(fCheckbox87);
		float fSlow343 = fConst1 * float(fHslider229);
		float fSlow344 = fConst1 * float(fHslider230);
		float fSlow345 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider231));
		float fSlow346 = fConst1 * float(fHslider232);
		float fSlow347 = float(fHslider233);
		float fSlow348 = float(fHslider234);
		float fSlow349 = float(fHslider235);
		float fSlow350 = float(fHslider236);
		float fSlow351 = float(fHslider237);
		float fSlow352 = float(fHslider238);
		float fSlow353 = float(fHslider239);
		float fSlow354 = float(fHslider240);
		float fSlow355 = float(fHslider241);
		float fSlow356 = float(fHslider242);
		float fSlow357 = float(fHslider243);
		float fSlow358 = float(fHslider244);
		float fSlow359 = float(fHslider245);
		float fSlow360 = float(fHslider246);
		float fSlow361 = float(fHslider247);
		float fSlow362 = float(fHslider248);
		float fSlow363 = float(fHslider249);
		float fSlow364 = float(fHslider250);
		float fSlow365 = float(fHslider251);
		float fSlow366 = float(fHslider252);
		float fSlow367 = float(fHslider253);
		float fSlow368 = float(fHslider254);
		float fSlow369 = float(fHslider255);
		float fSlow370 = float(fHslider256);
		float fSlow371 = float(fHslider257);
		float fSlow372 = float(fHslider258);
		float fSlow373 = float(fHslider259);
		float fSlow374 = float(fHslider260);
		float fSlow375 = float(fHslider261);
		float fSlow376 = float(fHslider262);
		float fSlow377 = float(fHslider263);
		float fSlow378 = float(fHslider264);
		float fSlow379 = fConst1 * float(fHslider265);
		float fSlow380 = fConst1 * float(fHslider266);
		float fSlow381 = float(fHslider267);
		float fSlow382 = float(fHslider268);
		float fSlow383 = float(fHslider269);
		float fSlow384 = float(fHslider270);
		float fSlow385 = float(fHslider271);
		float fSlow386 = float(fHslider272);
		float fSlow387 = float(fHslider273);
		float fSlow388 = float(fHslider274);
		float fSlow389 = float(fHslider275);
		float fSlow390 = float(fHslider276);
		float fSlow391 = float(fHslider277);
		float fSlow392 = float(fHslider278);
		float fSlow393 = float(fHslider279);
		float fSlow394 = float(fHslider280);
		float fSlow395 = float(fHslider281);
		float fSlow396 = float(fHslider282);
		float fSlow397 = fConst1 * float(fHslider283);
		float fSlow398 = fConst1 * float(fHslider284);
		float fSlow399 = fConst1 * float(fHslider285);
		float fSlow400 = fConst1 * float(fHslider286);
		float fSlow401 = fConst1 * float(fHslider287);
		float fSlow402 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider288));
		float fSlow403 = fConst1 * float(fHslider289);
		float fSlow404 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider290));
		float fSlow405 = fConst1 * float(fHslider291);
		float fSlow406 = fConst1 * float(fHslider292);
		float fSlow407 = float(fCheckbox88);
		float fSlow408 = float(fCheckbox89);
		float fSlow409 = float(fCheckbox90);
		float fSlow410 = float(fCheckbox91);
		float fSlow411 = float(fCheckbox92);
		float fSlow412 = float(fCheckbox93);
		float fSlow413 = float(fCheckbox94);
		float fSlow414 = float(fCheckbox95);
		float fSlow415 = float(fCheckbox96);
		float fSlow416 = float(fCheckbox97);
		float fSlow417 = float(fCheckbox98);
		float fSlow418 = float(fCheckbox99);
		float fSlow419 = float(fCheckbox100);
		float fSlow420 = float(fCheckbox101);
		float fSlow421 = float(fCheckbox102);
		float fSlow422 = float(fCheckbox103);
		float fSlow423 = float(fCheckbox104);
		float fSlow424 = float(fHslider293);
		float fSlow425 = float(fHslider294);
		float fSlow426 = float(fHslider295);
		float fSlow427 = float(fHslider296);
		float fSlow428 = float(fHslider297);
		float fSlow429 = float(fHslider298);
		float fSlow430 = float(fHslider299);
		float fSlow431 = float(fHslider300);
		float fSlow432 = float(fHslider301);
		float fSlow433 = float(fHslider302);
		float fSlow434 = float(fHslider303);
		float fSlow435 = float(fHslider304);
		float fSlow436 = float(fHslider305);
		float fSlow437 = float(fHslider306);
		float fSlow438 = float(fHslider307);
		float fSlow439 = float(fHslider308);
		float fSlow440 = fConst1 * float(fHslider309);
		float fSlow441 = fConst1 * float(fHslider310);
		float fSlow442 = float(fHslider311);
		float fSlow443 = float(fHslider312);
		float fSlow444 = float(fHslider313);
		float fSlow445 = float(fHslider314);
		float fSlow446 = float(fHslider315);
		float fSlow447 = float(fHslider316);
		float fSlow448 = float(fHslider317);
		float fSlow449 = float(fHslider318);
		float fSlow450 = float(fHslider319);
		float fSlow451 = float(fHslider320);
		float fSlow452 = float(fHslider321);
		float fSlow453 = float(fHslider322);
		float fSlow454 = float(fHslider323);
		float fSlow455 = float(fHslider324);
		float fSlow456 = float(fHslider325);
		float fSlow457 = float(fHslider326);
		float fSlow458 = fConst1 * float(fHslider327);
		float fSlow459 = fConst1 * float(fHslider328);
		float fSlow460 = fConst1 * float(fHslider329);
		float fSlow461 = fConst1 * float(fHslider330);
		float fSlow462 = fConst1 * float(fHslider331);
		float fSlow463 = fConst1 * float(fHslider332);
		float fSlow464 = fConst1 * float(fHslider333);
		float fSlow465 = fConst1 * std::pow(1e+01f, 0.05f * float(fHslider334));
		float fSlow466 = float(fCheckbox105);
		float fSlow467 = fConst1 * float(fHslider335);
		float fSlow468 = fConst1 * float(fHslider336);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec1[0] = fSlow0 + fConst2 * fRec1[1];
			float fTemp0 = fRec0[1] + fSlow1 * fRec1[0];
			fRec0[0] = fTemp0 - std::floor(fTemp0);
			int iTemp1 = int(16.0f * fRec0[0]);
			iVec1[0] = iTemp1;
			fHbargraph0 = FAUSTFLOAT(float(iTemp1));
			fRec3[0] = fSlow2 + fConst2 * fRec3[1];
			int iTemp2 = std::fabs(fRec3[0]) < 1.1920929e-07f;
			float fTemp3 = ((iTemp2) ? 0.0f : std::exp(0.0f - fConst4 / ((iTemp2) ? 1.0f : fRec3[0])));
			fRec61[0] = fSlow3 + fConst2 * fRec61[1];
			float fTemp4 = fRec61[0] + 5.0f;
			int iTemp5 = fTemp4 < 23.0f;
			int iTemp6 = fTemp4 < 24.0f;
			float fTemp7 = fRec61[0] + -18.0f;
			int iTemp8 = fTemp4 < 22.0f;
			float fTemp9 = fRec61[0] + -17.0f;
			int iTemp10 = fTemp4 < 21.0f;
			float fTemp11 = fRec61[0] + -16.0f;
			int iTemp12 = fTemp4 < 2e+01f;
			float fTemp13 = fRec61[0] + -15.0f;
			int iTemp14 = fTemp4 < 19.0f;
			float fTemp15 = fRec61[0] + -14.0f;
			int iTemp16 = fTemp4 < 18.0f;
			int iTemp17 = fTemp4 < 17.0f;
			int iTemp18 = fTemp4 < 16.0f;
			int iTemp19 = fTemp4 < 15.0f;
			int iTemp20 = fTemp4 < 14.0f;
			float fTemp21 = fRec61[0] + -9.0f;
			int iTemp22 = fTemp4 < 13.0f;
			float fTemp23 = fRec61[0] + -8.0f;
			int iTemp24 = fTemp4 < 12.0f;
			float fTemp25 = fRec61[0] + -7.0f;
			int iTemp26 = fTemp4 < 11.0f;
			float fTemp27 = fRec61[0] + -6.0f;
			int iTemp28 = fTemp4 < 1e+01f;
			float fTemp29 = fRec61[0] + -5.0f;
			float fTemp30 = 5e+01f * fTemp29;
			int iTemp31 = fTemp4 < 9.0f;
			float fTemp32 = fRec61[0] + -4.0f;
			int iTemp33 = fTemp4 < 8.0f;
			float fTemp34 = fRec61[0] + -3.0f;
			float fTemp35 = 5e+01f * fTemp34;
			int iTemp36 = fTemp4 < 7.0f;
			float fTemp37 = fRec61[0] + -2.0f;
			int iTemp38 = fTemp4 < 6.0f;
			float fTemp39 = fRec61[0] + -1.0f;
			int iTemp40 = fTemp4 < 5.0f;
			float fTemp41 = 3.5e+02f * fRec61[0];
			int iTemp42 = fTemp4 < 4.0f;
			float fTemp43 = fRec61[0] + 1.0f;
			float fTemp44 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? 4.95e+03f : ((iTemp40) ? 4.95e+03f - 2.2e+03f * fTemp43 : 2.75e+03f)) : ((iTemp38) ? fTemp41 + 2.75e+03f : 3.1e+03f)) : ((iTemp36) ? 2.4e+02f * fTemp39 + 3.1e+03f : 3.34e+03f)) : ((iTemp33) ? 3.34e+03f - 4.4e+02f * fTemp37 : 2.9e+03f)) : ((iTemp31) ? fTemp35 + 2.9e+03f : 2.95e+03f)) : ((iTemp28) ? 4e+02f * fTemp32 + 2.95e+03f : 3.35e+03f)) : ((iTemp26) ? 3.35e+03f - fTemp30 : 3.3e+03f)) : ((iTemp24) ? 2.9e+02f * fTemp27 + 3.3e+03f : 3.59e+03f)) : ((iTemp22) ? 3.59e+03f - 2.9e+02f * fTemp25 : 3.3e+03f)) : ((iTemp20) ? 1e+02f * fTemp23 + 3.3e+03f : 3.4e+03f)) : ((iTemp19) ? 1.55e+03f * fTemp21 + 3.4e+03f : 4.95e+03f)) : 4.95e+03f) : 4.95e+03f) : 4.95e+03f) : 4.95e+03f) : ((iTemp12) ? 4.95e+03f - 1.7e+03f * fTemp15 : 3.25e+03f)) : ((iTemp10) ? 3.3e+02f * fTemp13 + 3.25e+03f : 3.58e+03f)) : ((iTemp8) ? 3.58e+03f - 4e+01f * fTemp11 : 3.54e+03f)) : ((iTemp5) ? 3.54e+03f - 5.4e+02f * fTemp9 : 3e+03f)) : ((iTemp6) ? 3e+02f * fTemp7 + 3e+03f : 3.3e+03f));
			float fTemp45 = std::tan(fConst240 * fTemp44);
			float fTemp46 = 2e+01f * fTemp13;
			float fTemp47 = fRec61[0] + -13.0f;
			float fTemp48 = fRec61[0] + -11.0f;
			float fTemp49 = 8e+01f * fTemp48;
			float fTemp50 = fRec61[0] + -1e+01f;
			float fTemp51 = 2e+01f * fTemp21;
			float fTemp52 = 2e+01f * fTemp29;
			float fTemp53 = 2e+01f * fTemp32;
			float fTemp54 = 1e+01f * fRec61[0];
			int iTemp55 = fTemp4 < 3.0f;
			float fTemp56 = fRec61[0] + 2.0f;
			int iTemp57 = fTemp4 < 2.0f;
			float fTemp58 = fRec61[0] + 3.0f;
			int iTemp59 = fTemp4 < 1.0f;
			int iTemp60 = fTemp4 < 0.0f;
			float fTemp61 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 1.4e+02f : ((iTemp59) ? 6e+01f * fTemp4 + 1.4e+02f : 2e+02f)) : 2e+02f) : ((iTemp55) ? 2e+02f - 65.0f * fTemp58 : 135.0f)) : ((iTemp42) ? 65.0f * fTemp56 + 135.0f : 2e+02f)) : ((iTemp40) ? 2e+02f - 7e+01f * fTemp43 : 1.3e+02f)) : ((iTemp38) ? 1.3e+02f - fTemp54 : 1.2e+02f)) : 1.2e+02f) : 1.2e+02f) : 1.2e+02f) : ((iTemp28) ? fTemp53 + 1.2e+02f : 1.4e+02f)) : ((iTemp26) ? 1.4e+02f - fTemp52 : 1.2e+02f)) : 1.2e+02f) : 1.2e+02f) : 1.2e+02f) : ((iTemp19) ? fTemp51 + 1.2e+02f : 1.4e+02f)) : ((iTemp18) ? 6e+01f * fTemp50 + 1.4e+02f : 2e+02f)) : ((iTemp17) ? 2e+02f - fTemp49 : 1.2e+02f)) : 1.2e+02f) : ((iTemp14) ? 8e+01f * fTemp47 + 1.2e+02f : 2e+02f)) : ((iTemp12) ? 2e+02f - 6e+01f * fTemp15 : 1.4e+02f)) : ((iTemp10) ? 1.4e+02f - fTemp46 : 1.2e+02f)) : 1.2e+02f) : ((iTemp5) ? 15.0f * fTemp9 + 1.2e+02f : 135.0f)) : ((iTemp6) ? 135.0f - 15.0f * fTemp7 : 1.2e+02f)) / fTemp44;
			float fTemp62 = 1.0f / fTemp45;
			float fTemp63 = (fTemp62 + fTemp61) / fTemp45 + 1.0f;
			float fTemp64 = fTemp45 * fTemp63;
			float fTemp65 = fRec61[0] + -12.0f;
			float fTemp66 = ((iTemp24) ? 0.1f - 0.084151f * fTemp27 : 0.015849f);
			float fTemp67 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? 0.001f : ((iTemp55) ? 0.000778f * fTemp58 + 0.001f : 0.001778f)) : ((iTemp42) ? 0.001778f - 0.001147f * fTemp56 : 0.000631f)) : ((iTemp40) ? 0.099369f * fTemp43 + 0.000631f : 0.1f)) : ((iTemp38) ? 0.025893f * fRec61[0] + 0.1f : 0.125893f)) : ((iTemp36) ? 0.125893f - 0.086082f * fTemp39 : 0.039811f)) : ((iTemp33) ? 0.039811f - 0.029811f * fTemp37 : 0.01f)) : ((iTemp31) ? 0.005849f * fTemp34 + 0.01f : 0.015849f)) : ((iTemp28) ? 0.015849f - 0.00326f * fTemp32 : 0.012589f)) : ((iTemp26) ? 0.087411f * fTemp29 + 0.012589f : 0.1f)) : fTemp66) : ((iTemp22) ? 0.004104f * fTemp25 + 0.015849f : 0.019953f)) : 0.019953f) : ((iTemp19) ? 0.019953f - 0.016791f * fTemp21 : 0.003162f)) : ((iTemp18) ? 0.003162f - 0.001577f * fTemp50 : 0.001585f)) : ((iTemp17) ? 0.004725f * fTemp48 + 0.001585f : 0.00631f)) : ((iTemp16) ? 0.00631f - 0.003148f * fTemp65 : 0.003162f)) : ((iTemp14) ? 0.003162f - 0.002162f * fTemp47 : 0.001f)) : ((iTemp12) ? 0.078433f * fTemp15 + 0.001f : 0.079433f)) : ((iTemp10) ? 0.020567f * fTemp13 + 0.079433f : 0.1f)) : ((iTemp8) ? 0.1f - 0.068377f * fTemp11 : 0.031623f)) : ((iTemp5) ? 0.018496f * fTemp9 + 0.031623f : 0.050119f)) : 0.050119f);
			fRec64[0] = fSlow4 + fConst2 * fRec64[1];
			float fTemp68 = fRec63[1] + fConst4 * fRec64[0];
			fRec63[0] = fTemp68 - std::floor(fTemp68);
			fRec65[0] = fSlow5 + fConst2 * fRec65[1];
			fRec66[0] = fSlow6 + fConst2 * fRec66[1];
			fRec67[0] = fSlow7 + fConst2 * fRec67[1];
			float fTemp69 = std::max<float>(4e+01f, 0.5f * fRec67[0] * (fRec66[0] + 1.0f)) * (fRec65[0] * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec63[0]), 65535))] + 1.0f);
			float fTemp70 = 0.0036666666f * (4e+02f - fTemp69) + 3.0f;
			float fTemp71 = std::max<float>(1.1920929e-07f, std::fabs(fTemp69));
			float fTemp72 = fRec69[1] + fConst4 * fTemp71;
			float fTemp73 = fTemp72 + -1.0f;
			int iTemp74 = fTemp73 < 0.0f;
			fRec69[0] = ((iTemp74) ? fTemp72 : fTemp73);
			float fRec70 = ((iTemp74) ? fTemp72 : fTemp72 + fTemp73 * (1.0f - fConst0 / fTemp71));
			fRec71[0] = fSlow8 + fConst2 * fRec71[1];
			float fTemp75 = fRec71[0] * (2.0f * fRec70 + -1.0f);
			fRec68[0] = fTemp75 - (fRec68[2] * ((fTemp62 - fTemp61) / fTemp45 + 1.0f) + 2.0f * fRec68[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp45))) / fTemp63;
			float fTemp76 = 1e+02f * fTemp7;
			float fTemp77 = fRec61[0] + 4.0f;
			float fTemp78 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 3.5e+03f : ((iTemp59) ? 3.5e+03f - 2e+02f * fTemp4 : 3.3e+03f)) : ((iTemp57) ? 4e+02f * fTemp77 + 3.3e+03f : 3.7e+03f)) : ((iTemp55) ? 3.7e+03f - 2e+02f * fTemp58 : 3.5e+03f)) : 3.5e+03f) : ((iTemp40) ? 3.5e+03f - 1.05e+03f * fTemp43 : 2.45e+03f)) : ((iTemp38) ? fTemp41 + 2.45e+03f : 2.8e+03f)) : ((iTemp36) ? 2.5e+02f * fTemp39 + 2.8e+03f : 3.05e+03f)) : ((iTemp33) ? 3.05e+03f - 4.5e+02f * fTemp37 : 2.6e+03f)) : ((iTemp31) ? 75.0f * fTemp34 + 2.6e+03f : 2675.0f)) : ((iTemp28) ? 325.0f * fTemp32 + 2675.0f : 3e+03f)) : 3e+03f) : ((iTemp24) ? 3.5e+02f * fTemp27 + 3e+03f : 3.35e+03f)) : ((iTemp22) ? 3.35e+03f - 3.5e+02f * fTemp25 : 3e+03f)) : 3e+03f) : ((iTemp19) ? 9e+02f * fTemp21 + 3e+03f : 3.9e+03f)) : ((iTemp18) ? 3.9e+03f - 3e+02f * fTemp50 : 3.6e+03f)) : ((iTemp17) ? 3e+02f * fTemp48 + 3.6e+03f : 3.9e+03f)) : ((iTemp16) ? 3.9e+03f - 1e+02f * fTemp65 : 3.8e+03f)) : 3.8e+03f) : ((iTemp12) ? 3.8e+03f - 9e+02f * fTemp15 : 2.9e+03f)) : ((iTemp10) ? 3e+02f * fTemp13 + 2.9e+03f : 3.2e+03f)) : ((iTemp8) ? 5e+01f * fTemp11 + 3.2e+03f : 3.25e+03f)) : ((iTemp5) ? 3.25e+03f - 4.5e+02f * fTemp9 : 2.8e+03f)) : ((iTemp6) ? fTemp76 + 2.8e+03f : 2.9e+03f));
			float fTemp79 = std::tan(fConst240 * fTemp78);
			float fTemp80 = 1e+01f * fTemp9;
			float fTemp81 = 1e+01f * fTemp13;
			float fTemp82 = 5e+01f * fTemp15;
			float fTemp83 = 2e+01f * fTemp50;
			float fTemp84 = 1e+01f * fTemp29;
			float fTemp85 = 1e+01f * fTemp32;
			float fTemp86 = 6e+01f * fTemp43;
			float fTemp87 = 2e+01f * fTemp58;
			float fTemp88 = 2e+01f * fTemp4;
			float fTemp89 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 1.3e+02f : ((iTemp59) ? fTemp88 + 1.3e+02f : 1.5e+02f)) : 1.5e+02f) : ((iTemp55) ? 1.5e+02f - fTemp87 : 1.3e+02f)) : ((iTemp42) ? 5e+01f * fTemp56 + 1.3e+02f : 1.8e+02f)) : ((iTemp40) ? 1.8e+02f - fTemp86 : 1.2e+02f)) : 1.2e+02f) : 1.2e+02f) : 1.2e+02f) : 1.2e+02f) : ((iTemp28) ? fTemp85 + 1.2e+02f : 1.3e+02f)) : ((iTemp26) ? 1.3e+02f - fTemp84 : 1.2e+02f)) : 1.2e+02f) : 1.2e+02f) : 1.2e+02f) : ((iTemp19) ? 1e+01f * fTemp21 + 1.2e+02f : 1.3e+02f)) : ((iTemp18) ? fTemp83 + 1.3e+02f : 1.5e+02f)) : ((iTemp17) ? 1.5e+02f - 3e+01f * fTemp48 : 1.2e+02f)) : 1.2e+02f) : ((iTemp14) ? 6e+01f * fTemp47 + 1.2e+02f : 1.8e+02f)) : ((iTemp12) ? 1.8e+02f - fTemp82 : 1.3e+02f)) : ((iTemp10) ? 1.3e+02f - fTemp81 : 1.2e+02f)) : 1.2e+02f) : ((iTemp5) ? fTemp80 + 1.2e+02f : 1.3e+02f)) : ((iTemp6) ? 1.3e+02f - 1e+01f * fTemp7 : 1.2e+02f)) / fTemp78;
			float fTemp90 = 1.0f / fTemp79;
			float fTemp91 = (fTemp90 + fTemp89) / fTemp79 + 1.0f;
			float fTemp92 = fTemp79 * fTemp91;
			float fTemp93 = ((iTemp16) ? 0.029314f * fTemp65 + 0.050119f : 0.079433f);
			float fTemp94 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 0.015849f : ((iTemp59) ? 0.001934f * fTemp4 + 0.015849f : 0.017783f)) : ((iTemp57) ? 0.017783f - 0.001934f * fTemp77 : 0.015849f)) : ((iTemp55) ? 0.023962f * fTemp58 + 0.015849f : 0.039811f)) : ((iTemp42) ? 0.039811f - 0.029811f * fTemp56 : 0.01f)) : ((iTemp40) ? 0.344813f * fTemp43 + 0.01f : 0.354813f)) : ((iTemp38) ? 0.354813f - 0.103624f * fRec61[0] : 0.251189f)) : ((iTemp36) ? 0.251189f - 0.171756f * fTemp39 : 0.079433f)) : ((iTemp33) ? 0.020567f * fTemp37 + 0.079433f : 0.1f)) : ((iTemp31) ? 0.1f - 0.060189f * fTemp34 : 0.039811f)) : ((iTemp28) ? 0.023285f * fTemp32 + 0.039811f : 0.063096f)) : ((iTemp26) ? 0.036904f * fTemp29 + 0.063096f : 0.1f)) : fTemp66) : ((iTemp22) ? 0.063584f * fTemp25 + 0.015849f : 0.079433f)) : ((iTemp20) ? 0.079433f - 0.04781f * fTemp23 : 0.031623f)) : ((iTemp19) ? 0.068377f * fTemp21 + 0.031623f : 0.1f)) : ((iTemp18) ? 0.1f - 0.09f * fTemp50 : 0.01f)) : ((iTemp17) ? 0.040119f * fTemp48 + 0.01f : 0.050119f)) : fTemp93) : ((iTemp14) ? 0.079433f - 0.069433f * fTemp47 : 0.01f)) : ((iTemp12) ? 0.388107f * fTemp15 + 0.01f : 0.398107f)) : ((iTemp10) ? 0.398107f - 0.198581f * fTemp13 : 0.199526f)) : ((iTemp8) ? 0.199526f - 0.099526f * fTemp11 : 0.1f)) : ((iTemp5) ? 0.151189f * fTemp9 + 0.1f : 0.251189f)) : ((iTemp6) ? 0.251189f - 0.051663f * fTemp7 : 0.199526f));
			fRec72[0] = fTemp75 - (fRec72[2] * ((fTemp90 - fTemp89) / fTemp79 + 1.0f) + 2.0f * fRec72[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp79))) / fTemp91;
			float fTemp95 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 2.8e+03f : ((iTemp59) ? 2.8e+03f - 1e+02f * fTemp4 : 2.7e+03f)) : 2.7e+03f) : ((iTemp55) ? 1.3e+02f * fTemp58 + 2.7e+03f : 2.83e+03f)) : ((iTemp42) ? 2.83e+03f - 3e+02f * fTemp56 : 2.53e+03f)) : ((iTemp40) ? 2.53e+03f - 2.8e+02f * fTemp43 : 2.25e+03f)) : ((iTemp38) ? 1.5e+02f * fRec61[0] + 2.25e+03f : 2.4e+03f)) : ((iTemp36) ? 2e+02f * fTemp39 + 2.4e+03f : 2.6e+03f)) : ((iTemp33) ? 2.6e+03f - 2e+02f * fTemp37 : 2.4e+03f)) : 2.4e+03f) : ((iTemp28) ? 3.5e+02f * fTemp32 + 2.4e+03f : 2.75e+03f)) : ((iTemp26) ? 2.75e+03f - fTemp30 : 2.7e+03f)) : ((iTemp24) ? 2e+02f * fTemp27 + 2.7e+03f : 2.9e+03f)) : ((iTemp22) ? 2.9e+03f - 2e+02f * fTemp25 : 2.7e+03f)) : ((iTemp20) ? 5e+01f * fTemp23 + 2.7e+03f : 2.75e+03f)) : ((iTemp19) ? 1.5e+02f * fTemp21 + 2.75e+03f : 2.9e+03f)) : ((iTemp18) ? 2.9e+03f - 1e+02f * fTemp50 : 2.8e+03f)) : ((iTemp17) ? 1.5e+02f * fTemp48 + 2.8e+03f : 2.95e+03f)) : ((iTemp16) ? 2.95e+03f - 1.2e+02f * fTemp65 : 2.83e+03f)) : ((iTemp14) ? 2.83e+03f - 1.3e+02f * fTemp47 : 2.7e+03f)) : ((iTemp12) ? 2.7e+03f - fTemp82 : 2.65e+03f)) : ((iTemp10) ? 2.65e+03f - 5e+01f * fTemp13 : 2.6e+03f)) : ((iTemp8) ? 2e+02f * fTemp11 + 2.6e+03f : 2.8e+03f)) : ((iTemp5) ? 2.8e+03f - 2e+02f * fTemp9 : 2.6e+03f)) : ((iTemp6) ? fTemp76 + 2.6e+03f : 2.7e+03f));
			float fTemp96 = std::tan(fConst240 * fTemp95);
			float fTemp97 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? 1.2e+02f : ((iTemp55) ? 1.2e+02f - fTemp87 : 1e+02f)) : ((iTemp42) ? 7e+01f * fTemp56 + 1e+02f : 1.7e+02f)) : ((iTemp40) ? 1.7e+02f - fTemp86 : 1.1e+02f)) : ((iTemp38) ? 1.1e+02f - fTemp54 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f) : ((iTemp28) ? fTemp53 + 1e+02f : 1.2e+02f)) : ((iTemp26) ? 1.2e+02f - fTemp52 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f) : ((iTemp19) ? fTemp51 + 1e+02f : 1.2e+02f)) : 1.2e+02f) : ((iTemp17) ? 1.2e+02f - 2e+01f * fTemp48 : 1e+02f)) : 1e+02f) : ((iTemp14) ? 7e+01f * fTemp47 + 1e+02f : 1.7e+02f)) : ((iTemp12) ? 1.7e+02f - fTemp82 : 1.2e+02f)) : ((iTemp10) ? 1.2e+02f - fTemp46 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f) / fTemp95;
			float fTemp98 = 1.0f / fTemp96;
			float fTemp99 = (fTemp98 + fTemp97) / fTemp96 + 1.0f;
			float fTemp100 = fTemp96 * fTemp99;
			float fTemp101 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 0.1f : ((iTemp59) ? 0.1f - 0.068377f * fTemp4 : 0.031623f)) : 0.031623f) : ((iTemp55) ? 0.126866f * fTemp58 + 0.031623f : 0.158489f)) : ((iTemp42) ? 0.158489f - 0.126866f * fTemp56 : 0.031623f)) : ((iTemp40) ? 0.32319f * fTemp43 + 0.031623f : 0.354813f)) : 0.354813f) : ((iTemp36) ? 0.354813f - 0.196324f * fTemp39 : 0.158489f)) : ((iTemp33) ? 0.158489f - 0.069364f * fTemp37 : 0.089125f)) : ((iTemp31) ? 0.089125f - 0.064006f * fTemp34 : 0.025119f)) : ((iTemp28) ? 0.045676f * fTemp32 + 0.025119f : 0.070795f)) : ((iTemp26) ? 0.055098f * fTemp29 + 0.070795f : 0.125893f)) : ((iTemp24) ? 0.125893f - 0.062797f * fTemp27 : 0.063096f)) : ((iTemp22) ? 0.063096f - 0.012977f * fTemp25 : 0.050119f)) : ((iTemp20) ? 0.020676f * fTemp23 + 0.050119f : 0.070795f)) : ((iTemp19) ? 0.070795f - 0.045676f * fTemp21 : 0.025119f)) : ((iTemp18) ? 0.152709f * fTemp50 + 0.025119f : 0.177828f)) : ((iTemp17) ? 0.177828f - 0.127709f * fTemp48 : 0.050119f)) : fTemp93) : ((iTemp14) ? 0.079433f - 0.06165f * fTemp47 : 0.017783f)) : ((iTemp12) ? 0.428901f * fTemp15 + 0.017783f : 0.446684f)) : ((iTemp10) ? 0.446684f - 0.195495f * fTemp13 : 0.251189f)) : ((iTemp8) ? 0.251189f - 0.125296f * fTemp11 : 0.125893f)) : ((iTemp5) ? 0.125296f * fTemp9 + 0.125893f : 0.251189f)) : ((iTemp6) ? 0.251189f - 0.109935f * fTemp7 : 0.141254f));
			fRec73[0] = fTemp75 - (fRec73[2] * ((fTemp98 - fTemp97) / fTemp96 + 1.0f) + 2.0f * fRec73[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp96))) / fTemp99;
			float fTemp102 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 1.15e+03f : ((iTemp59) ? 4.5e+02f * fTemp4 + 1.15e+03f : 1.6e+03f)) : ((iTemp57) ? 1e+02f * fTemp77 + 1.6e+03f : 1.7e+03f)) : ((iTemp55) ? 1.7e+03f - 9e+02f * fTemp58 : 8e+02f)) : ((iTemp42) ? 8e+02f - 1e+02f * fTemp56 : 7e+02f)) : ((iTemp40) ? 3.4e+02f * fTemp43 + 7e+02f : 1.04e+03f)) : ((iTemp38) ? 5.8e+02f * fRec61[0] + 1.04e+03f : 1.62e+03f)) : ((iTemp36) ? 1.3e+02f * fTemp39 + 1.62e+03f : 1.75e+03f)) : ((iTemp33) ? 1.75e+03f - 1e+03f * fTemp37 : 7.5e+02f)) : ((iTemp31) ? 7.5e+02f - 1.5e+02f * fTemp34 : 6e+02f)) : ((iTemp28) ? 5.2e+02f * fTemp32 + 6e+02f : 1.12e+03f)) : ((iTemp26) ? 6.8e+02f * fTemp29 + 1.12e+03f : 1.8e+03f)) : ((iTemp24) ? 5e+01f * fTemp27 + 1.8e+03f : 1.85e+03f)) : ((iTemp22) ? 1.85e+03f - 1.03e+03f * fTemp25 : 8.2e+02f)) : ((iTemp20) ? 8.2e+02f - 1.9e+02f * fTemp23 : 6.3e+02f)) : ((iTemp19) ? 5.2e+02f * fTemp21 + 6.3e+02f : 1.15e+03f)) : ((iTemp18) ? 8.5e+02f * fTemp50 + 1.15e+03f : 2e+03f)) : ((iTemp17) ? 1.4e+02f * fTemp48 + 2e+03f : 2.14e+03f)) : ((iTemp16) ? 2.14e+03f - 1.34e+03f * fTemp65 : 8e+02f)) : ((iTemp14) ? 8e+02f - 1e+02f * fTemp47 : 7e+02f)) : ((iTemp12) ? 3.8e+02f * fTemp15 + 7e+02f : 1.08e+03f)) : ((iTemp10) ? 6.2e+02f * fTemp13 + 1.08e+03f : 1.7e+03f)) : ((iTemp8) ? 1.7e+02f * fTemp11 + 1.7e+03f : 1.87e+03f)) : ((iTemp5) ? 1.87e+03f - 1.07e+03f * fTemp9 : 8e+02f)) : ((iTemp6) ? 8e+02f - 2e+02f * fTemp7 : 6e+02f));
			float fTemp103 = 2.0f * fTemp69 + 3e+01f;
			float fTemp104 = (((fTemp102 >= 1.3e+03f) & (fTemp69 >= 2e+02f)) ? fTemp102 - 0.00095238094f * (fTemp69 + -2e+02f) * (fTemp102 + -1.3e+03f) : ((fTemp102 <= fTemp103) ? fTemp103 : fTemp102));
			float fTemp105 = std::tan(fConst240 * fTemp104);
			float fTemp106 = 1e+01f * fTemp43;
			float fTemp107 = 2e+01f * fTemp56;
			float fTemp108 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 9e+01f : ((iTemp59) ? 9e+01f - 1e+01f * fTemp4 : 8e+01f)) : ((iTemp57) ? 2e+01f * fTemp77 + 8e+01f : 1e+02f)) : ((iTemp55) ? 1e+02f - fTemp87 : 8e+01f)) : ((iTemp42) ? 8e+01f - fTemp107 : 6e+01f)) : ((iTemp40) ? fTemp106 + 6e+01f : 7e+01f)) : ((iTemp38) ? fTemp54 + 7e+01f : 8e+01f)) : ((iTemp36) ? 1e+01f * fTemp39 + 8e+01f : 9e+01f)) : ((iTemp33) ? 9e+01f - 1e+01f * fTemp37 : 8e+01f)) : 8e+01f) : ((iTemp28) ? fTemp85 + 8e+01f : 9e+01f)) : ((iTemp26) ? 9e+01f - fTemp84 : 8e+01f)) : ((iTemp24) ? 1e+01f * fTemp27 + 8e+01f : 9e+01f)) : ((iTemp22) ? 9e+01f - 1e+01f * fTemp25 : 8e+01f)) : ((iTemp20) ? 8e+01f - 2e+01f * fTemp23 : 6e+01f)) : ((iTemp19) ? 3e+01f * fTemp21 + 6e+01f : 9e+01f)) : ((iTemp18) ? 1e+01f * fTemp50 + 9e+01f : 1e+02f)) : ((iTemp17) ? 1e+02f - 1e+01f * fTemp48 : 9e+01f)) : ((iTemp16) ? 9e+01f - 1e+01f * fTemp65 : 8e+01f)) : ((iTemp14) ? 8e+01f - 2e+01f * fTemp47 : 6e+01f)) : ((iTemp12) ? 3e+01f * fTemp15 + 6e+01f : 9e+01f)) : ((iTemp10) ? 9e+01f - fTemp81 : 8e+01f)) : ((iTemp8) ? 1e+01f * fTemp11 + 8e+01f : 9e+01f)) : ((iTemp5) ? 9e+01f - fTemp80 : 8e+01f)) : ((iTemp6) ? 8e+01f - 2e+01f * fTemp7 : 6e+01f)) / fTemp104;
			float fTemp109 = 1.0f / fTemp105;
			float fTemp110 = (fTemp109 + fTemp108) / fTemp105 + 1.0f;
			float fTemp111 = fTemp105 * fTemp110;
			float fTemp112 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 0.630957f : ((iTemp59) ? 0.630957f - 0.567861f * fTemp4 : 0.063096f)) : ((iTemp57) ? 0.036904f * fTemp77 + 0.063096f : 0.1f)) : ((iTemp55) ? 0.254813f * fTemp58 + 0.1f : 0.354813f)) : ((iTemp42) ? 0.354813f - 0.103624f * fTemp56 : 0.251189f)) : ((iTemp40) ? 0.195495f * fTemp43 + 0.251189f : 0.446684f)) : ((iTemp38) ? 0.446684f - 0.195495f * fRec61[0] : 0.251189f)) : ((iTemp36) ? 0.251189f - 0.219566f * fTemp39 : 0.031623f)) : ((iTemp33) ? 0.250215f * fTemp37 + 0.031623f : 0.281838f)) : ((iTemp31) ? 0.281838f - 0.181838f * fTemp34 : 0.1f)) : ((iTemp28) ? 0.401187f * fTemp32 + 0.1f : 0.501187f)) : ((iTemp26) ? 0.501187f - 0.301661f * fTemp29 : 0.199526f)) : ((iTemp24) ? 0.199526f - 0.13643f * fTemp27 : 0.063096f)) : ((iTemp22) ? 0.253132f * fTemp25 + 0.063096f : 0.316228f)) : ((iTemp20) ? 0.316228f - 0.216228f * fTemp23 : 0.1f)) : ((iTemp19) ? 0.401187f * fTemp21 + 0.1f : 0.501187f)) : ((iTemp18) ? 0.501187f - 0.401187f * fTemp50 : 0.1f)) : ((iTemp17) ? 0.151189f * fTemp48 + 0.1f : 0.251189f)) : ((iTemp16) ? 0.030649f * fTemp65 + 0.251189f : 0.281838f)) : ((iTemp14) ? 0.281838f - 0.123349f * fTemp47 : 0.158489f)) : ((iTemp12) ? 0.342698f * fTemp15 + 0.158489f : 0.501187f)) : ((iTemp10) ? 0.501187f - 0.301661f * fTemp13 : 0.199526f)) : ((iTemp8) ? 0.199526f - 0.021698f * fTemp11 : 0.177828f)) : ((iTemp5) ? 0.1384f * fTemp9 + 0.177828f : 0.316228f)) : ((iTemp6) ? 0.316228f - 0.216228f * fTemp7 : 0.1f));
			fRec74[0] = fTemp75 - (fRec74[2] * ((fTemp109 - fTemp108) / fTemp105 + 1.0f) + 2.0f * fRec74[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp105))) / fTemp110;
			float fTemp113 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 8e+02f : ((iTemp59) ? 8e+02f - 4e+02f * fTemp4 : 4e+02f)) : ((iTemp57) ? 4e+02f - 5e+01f * fTemp77 : 3.5e+02f)) : ((iTemp55) ? 1e+02f * fTemp58 + 3.5e+02f : 4.5e+02f)) : ((iTemp42) ? 4.5e+02f - 125.0f * fTemp56 : 325.0f)) : ((iTemp40) ? 275.0f * fTemp43 + 325.0f : 6e+02f)) : ((iTemp38) ? 6e+02f - 2e+02f * fRec61[0] : 4e+02f)) : ((iTemp36) ? 4e+02f - 1.5e+02f * fTemp39 : 2.5e+02f)) : ((iTemp33) ? 1.5e+02f * fTemp37 + 2.5e+02f : 4e+02f)) : ((iTemp31) ? 4e+02f - fTemp35 : 3.5e+02f)) : ((iTemp28) ? 3.1e+02f * fTemp32 + 3.5e+02f : 6.6e+02f)) : ((iTemp26) ? 6.6e+02f - 2.2e+02f * fTemp29 : 4.4e+02f)) : ((iTemp24) ? 4.4e+02f - 1.7e+02f * fTemp27 : 2.7e+02f)) : ((iTemp22) ? 1.6e+02f * fTemp25 + 2.7e+02f : 4.3e+02f)) : ((iTemp20) ? 4.3e+02f - 6e+01f * fTemp23 : 3.7e+02f)) : ((iTemp19) ? 4.3e+02f * fTemp21 + 3.7e+02f : 8e+02f)) : ((iTemp18) ? 8e+02f - 4.5e+02f * fTemp50 : 3.5e+02f)) : ((iTemp17) ? 3.5e+02f - fTemp49 : 2.7e+02f)) : ((iTemp16) ? 1.8e+02f * fTemp65 + 2.7e+02f : 4.5e+02f)) : ((iTemp14) ? 4.5e+02f - 125.0f * fTemp47 : 325.0f)) : ((iTemp12) ? 325.0f * (fTemp15 + 1.0f) : 6.5e+02f)) : ((iTemp10) ? 6.5e+02f - 2.5e+02f * fTemp13 : 4e+02f)) : ((iTemp8) ? 4e+02f - 1.1e+02f * fTemp11 : 2.9e+02f)) : ((iTemp5) ? 1.1e+02f * fTemp9 + 2.9e+02f : 4e+02f)) : ((iTemp6) ? 4e+02f - 5e+01f * fTemp7 : 3.5e+02f));
			float fTemp114 = ((fTemp113 <= fTemp69) ? fTemp69 : fTemp113);
			float fTemp115 = std::tan(fConst240 * fTemp114);
			float fTemp116 = ((iTemp5) ? ((iTemp8) ? ((iTemp10) ? ((iTemp12) ? ((iTemp14) ? ((iTemp16) ? ((iTemp17) ? ((iTemp18) ? ((iTemp19) ? ((iTemp20) ? ((iTemp22) ? ((iTemp24) ? ((iTemp26) ? ((iTemp28) ? ((iTemp31) ? ((iTemp33) ? ((iTemp36) ? ((iTemp38) ? ((iTemp40) ? ((iTemp42) ? ((iTemp55) ? ((iTemp57) ? ((iTemp59) ? ((iTemp60) ? 8e+01f : ((iTemp59) ? 8e+01f - fTemp88 : 6e+01f)) : ((iTemp57) ? 6e+01f - 1e+01f * fTemp77 : 5e+01f)) : ((iTemp55) ? fTemp87 + 5e+01f : 7e+01f)) : ((iTemp42) ? 7e+01f - fTemp107 : 5e+01f)) : ((iTemp40) ? fTemp106 + 5e+01f : 6e+01f)) : ((iTemp38) ? 6e+01f - 2e+01f * fRec61[0] : 4e+01f)) : ((iTemp36) ? 2e+01f * fTemp39 + 4e+01f : 6e+01f)) : ((iTemp33) ? 6e+01f - 2e+01f * fTemp37 : 4e+01f)) : 4e+01f) : ((iTemp28) ? 4e+01f * (fTemp32 + 1.0f) : 8e+01f)) : ((iTemp26) ? 8e+01f - fTemp84 : 7e+01f)) : ((iTemp24) ? 7e+01f - 3e+01f * fTemp27 : 4e+01f)) : 4e+01f) : 4e+01f) : ((iTemp19) ? 4e+01f * (fTemp21 + 1.0f) : 8e+01f)) : ((iTemp18) ? 8e+01f - fTemp83 : 6e+01f)) : 6e+01f) : ((iTemp16) ? 6e+01f - 2e+01f * fTemp65 : 4e+01f)) : ((iTemp14) ? 1e+01f * fTemp47 + 4e+01f : 5e+01f)) : 5e+01f) : ((iTemp10) ? fTemp46 + 5e+01f : 7e+01f)) : ((iTemp8) ? 7e+01f - 3e+01f * fTemp11 : 4e+01f)) : ((iTemp5) ? 3e+01f * fTemp9 + 4e+01f : 7e+01f)) : ((iTemp6) ? 7e+01f - 3e+01f * fTemp7 : 4e+01f)) / fTemp114;
			float fTemp117 = 1.0f / fTemp115;
			float fTemp118 = (fTemp117 + fTemp116) / fTemp115 + 1.0f;
			float fTemp119 = fTemp115 * fTemp118;
			fRec75[0] = fTemp75 - (fRec75[2] * ((fTemp117 - fTemp116) / fTemp115 + 1.0f) + 2.0f * fRec75[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp115))) / fTemp118;
			fRec76[0] = fSlow9 + fConst2 * fRec76[1];
			fRec77[0] = fSlow10 + fConst2 * fRec77[1];
			fRec78[0] = fSlow11 + fConst2 * fRec78[1];
			float fTemp120 = std::tan(fConst240 * fRec78[0]);
			float fTemp121 = 1.0f / fTemp120;
			float fTemp122 = (fTemp121 + 1.4142135f) / fTemp120 + 1.0f;
			fRec80[0] = fSlow12 + fConst2 * fRec80[1];
			float fTemp123 = std::tan(fConst240 * fRec80[0]);
			float fTemp124 = 1.0f / fTemp123;
			float fTemp125 = (fTemp124 + 1.4142135f) / fTemp123 + 1.0f;
			float fTemp126 = mydsp_faustpower2_f(fTemp123);
			int iTemp127 = iTemp1 >= 8;
			int iTemp128 = iTemp1 >= 4;
			int iTemp129 = iTemp1 >= 2;
			int iTemp130 = iTemp1 >= 1;
			int iTemp131 = iTemp1 >= 3;
			int iTemp132 = iTemp1 >= 6;
			int iTemp133 = iTemp1 >= 5;
			int iTemp134 = iTemp1 >= 7;
			int iTemp135 = iTemp1 >= 12;
			int iTemp136 = iTemp1 >= 10;
			int iTemp137 = iTemp1 >= 9;
			int iTemp138 = iTemp1 >= 11;
			int iTemp139 = iTemp1 >= 14;
			int iTemp140 = iTemp1 >= 13;
			int iTemp141 = iTemp1 >= 15;
			float fTemp142 = float(iTemp1 != iVec1[1]);
			float fTemp143 = fSlow29 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow28 : fSlow27) : ((iTemp140) ? fSlow26 : fSlow25)) : ((iTemp136) ? ((iTemp138) ? fSlow24 : fSlow23) : ((iTemp137) ? fSlow22 : fSlow21))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow20 : fSlow19) : ((iTemp133) ? fSlow18 : fSlow17)) : ((iTemp129) ? ((iTemp131) ? fSlow16 : fSlow15) : ((iTemp130) ? fSlow14 : fSlow13))));
			int iTemp144 = int(fTemp143);
			fRec82[0] = ((iTemp144) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow45 : fSlow44) : ((iTemp140) ? fSlow43 : fSlow42)) : ((iTemp136) ? ((iTemp138) ? fSlow41 : fSlow40) : ((iTemp137) ? fSlow39 : fSlow38))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow37 : fSlow36) : ((iTemp133) ? fSlow35 : fSlow34)) : ((iTemp129) ? ((iTemp131) ? fSlow33 : fSlow32) : ((iTemp130) ? fSlow31 : fSlow30)))) : fRec82[1]);
			fRec83[0] = ((iTemp144) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow61 : fSlow60) : ((iTemp140) ? fSlow59 : fSlow58)) : ((iTemp136) ? ((iTemp138) ? fSlow57 : fSlow56) : ((iTemp137) ? fSlow55 : fSlow54))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow53 : fSlow52) : ((iTemp133) ? fSlow51 : fSlow50)) : ((iTemp129) ? ((iTemp131) ? fSlow49 : fSlow48) : ((iTemp130) ? fSlow47 : fSlow46)))) : fRec83[1]);
			fRec85[0] = fSlow62 + fConst2 * fRec85[1];
			float fTemp145 = fRec84[1] + fConst4 * fRec85[0];
			fRec84[0] = fTemp145 - std::floor(fTemp145);
			fRec87[0] = fSlow63 + fConst2 * fRec87[1];
			fRec88[0] = ((iTemp144) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow79 : fSlow78) : ((iTemp140) ? fSlow77 : fSlow76)) : ((iTemp136) ? ((iTemp138) ? fSlow75 : fSlow74) : ((iTemp137) ? fSlow73 : fSlow72))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow71 : fSlow70) : ((iTemp133) ? fSlow69 : fSlow68)) : ((iTemp129) ? ((iTemp131) ? fSlow67 : fSlow66) : ((iTemp130) ? fSlow65 : fSlow64)))) : fRec88[1]);
			fRec89[0] = fSlow80 + fConst2 * fRec89[1];
			fRec86[0] = ((iTemp144) ? std::max<float>(0.0f, fRec89[0] * (fRec88[0] * fRec87[0] + 1.0f)) : fRec86[1]);
			fRec92[0] = fSlow81 + fConst2 * fRec92[1];
			fRec93[0] = fSlow82 + fConst2 * fRec93[1];
			fRec91[0] = ((iTemp144) ? std::max<float>(6e+01f, fRec93[0] * (fRec88[0] * fRec92[0] + 1.0f)) : fRec91[1]);
			float fTemp146 = fRec90[1] + fConst4 * fRec91[0];
			fRec90[0] = fTemp146 - std::floor(fTemp146);
			fRec95[0] = fSlow83 + fConst2 * fRec95[1];
			fRec94[0] = std::max<float>(fRec94[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst0 * fRec95[0])), fTemp143);
			fRec81[0] = fRec94[0] * std::sin(6.2831855f * fRec90[0] + fRec86[0] * std::sin(6.2831855f * fRec84[0])) * (0.3f * fRec83[0] + 1.0f) * (0.65f * fRec82[0] + 0.35f) - (fRec81[2] * ((fTemp124 + -1.4142135f) / fTemp123 + 1.0f) + 2.0f * fRec81[1] * (1.0f - 1.0f / fTemp126)) / fTemp125;
			fRec79[0] = (fRec81[1] * (0.0f - 2.0f / fTemp126) + fRec81[0] / fTemp126 + fRec81[2] / fTemp126) / fTemp125 - (fRec79[2] * ((fTemp121 + -1.4142135f) / fTemp120 + 1.0f) + 2.0f * fRec79[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp120))) / fTemp122;
			fRec96[0] = fSlow84 + fConst2 * fRec96[1];
			fRec97[0] = fSlow85 + fConst2 * fRec97[1];
			float fTemp147 = fSlow102 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow101 : fSlow100) : ((iTemp140) ? fSlow99 : fSlow98)) : ((iTemp136) ? ((iTemp138) ? fSlow97 : fSlow96) : ((iTemp137) ? fSlow95 : fSlow94))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow93 : fSlow92) : ((iTemp133) ? fSlow91 : fSlow90)) : ((iTemp129) ? ((iTemp131) ? fSlow89 : fSlow88) : ((iTemp130) ? fSlow87 : fSlow86))));
			int iTemp148 = int(fTemp147);
			fRec98[0] = ((iTemp148) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow118 : fSlow117) : ((iTemp140) ? fSlow116 : fSlow115)) : ((iTemp136) ? ((iTemp138) ? fSlow114 : fSlow113) : ((iTemp137) ? fSlow112 : fSlow111))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow110 : fSlow109) : ((iTemp133) ? fSlow108 : fSlow107)) : ((iTemp129) ? ((iTemp131) ? fSlow106 : fSlow105) : ((iTemp130) ? fSlow104 : fSlow103)))) : fRec98[1]);
			fRec99[0] = ((iTemp148) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow134 : fSlow133) : ((iTemp140) ? fSlow132 : fSlow131)) : ((iTemp136) ? ((iTemp138) ? fSlow130 : fSlow129) : ((iTemp137) ? fSlow128 : fSlow127))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow126 : fSlow125) : ((iTemp133) ? fSlow124 : fSlow123)) : ((iTemp129) ? ((iTemp131) ? fSlow122 : fSlow121) : ((iTemp130) ? fSlow120 : fSlow119)))) : fRec99[1]);
			fRec100[0] = fSlow135 + fConst2 * fRec100[1];
			float fTemp149 = std::tan(fConst240 * fRec100[0]);
			float fTemp150 = 1.0f / fTemp149;
			float fTemp151 = (fTemp150 + 1.4142135f) / fTemp149 + 1.0f;
			fRec102[0] = fSlow136 + fConst2 * fRec102[1];
			float fTemp152 = std::tan(fConst240 * fRec102[0]);
			float fTemp153 = 1.0f / fTemp152;
			float fTemp154 = (fTemp153 + 1.4142135f) / fTemp152 + 1.0f;
			float fTemp155 = mydsp_faustpower2_f(fTemp152);
			fRec106[0] = fSlow137 + fConst2 * fRec106[1];
			fRec108[0] = fSlow138 + fConst2 * fRec108[1];
			float fTemp156 = fRec107[1] + fConst4 * fRec108[0];
			fRec107[0] = fTemp156 - std::floor(fTemp156);
			float fTemp157 = fRec107[0] + fRec106[0];
			float fTemp158 = float(int(fTemp157));
			float fTemp159 = fTemp157 - fTemp158;
			fRec109[0] = fSlow144 + fConst2 * fRec109[1];
			float fTemp160 = fSlow145 * fRec109[0] * (fSlow143 * std::sin(6.2831855f * fTemp159) + fSlow142 * (1.0f - 4.0f * std::fabs(fTemp157 + (-0.5f - fTemp158))) + fSlow141 * (2.0f * fTemp159 + -1.0f) + fSlow140 * (float(fTemp159 < 0.5f) - float(fTemp159 >= 0.5f))) + 1.0f;
			fRec110[0] = fSlow146 + fConst2 * fRec110[1];
			fRec111[0] = ((iTemp148) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow162 : fSlow161) : ((iTemp140) ? fSlow160 : fSlow159)) : ((iTemp136) ? ((iTemp138) ? fSlow158 : fSlow157) : ((iTemp137) ? fSlow156 : fSlow155))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow154 : fSlow153) : ((iTemp133) ? fSlow152 : fSlow151)) : ((iTemp129) ? ((iTemp131) ? fSlow150 : fSlow149) : ((iTemp130) ? fSlow148 : fSlow147)))) : fRec111[1]);
			float fTemp161 = fRec111[0] * fRec110[0] + 1.0f;
			fRec112[0] = fSlow163 + fConst2 * fRec112[1];
			fRec105[0] = ((iTemp148) ? std::max<float>(6e+01f, fRec112[0] * fTemp161 * fTemp160) : fRec105[1]);
			float fTemp162 = fRec104[1] + fConst4 * fRec105[0];
			fRec104[0] = fTemp162 - std::floor(fTemp162);
			fRec115[0] = fSlow164 + fConst2 * fRec115[1];
			fRec114[0] = ((iTemp148) ? std::max<float>(6e+01f, fRec115[0] * fTemp161 * fTemp160) : fRec114[1]);
			float fTemp163 = fRec113[1] + fConst4 * fRec114[0];
			fRec113[0] = fTemp163 - std::floor(fTemp163);
			fRec117[0] = fConst241 + (fRec117[1] - std::floor(fConst241 + fRec117[1]));
			fRec116[0] = ((iTemp148) ? fRec117[0] : fRec116[1]);
			float fTemp164 = 44.0f * (fRec117[0] + (1.0f - (fRec116[0] + float(int(fRec117[0] + (1.0f - fRec116[0]))))));
			float fTemp165 = std::max<float>(1.0f, std::min<float>(4.0f, fTemp164));
			float fTemp166 = std::max<float>(0.0f, std::min<float>(1.0f, fTemp164));
			fRec119[0] = fSlow165 + fConst2 * fRec119[1];
			fRec120[0] = fSlow166 + fConst2 * fRec120[1];
			fRec118[0] = ((fTemp147 > 0.0f) ? fConst242 * std::min<float>(2.5e+03f, std::max<float>(1.2e+02f, 6.9444447f * std::max<float>(2e+01f, fRec120[0] * (fRec111[0] * fRec119[0] + 1.0f)))) : std::max<float>(0.0f, fRec118[1] + -1.0f));
			fRec127[0] = fConst245 * fRec128[1] + fConst244 * fRec127[1];
			fRec128[0] = float(1 - iVec0[1]) + fConst244 * fRec128[1] - fConst245 * fRec127[1];
			int iTemp167 = (fRec127[1] <= 0.0f) & (fRec127[0] > 0.0f);
			iRec129[0] = 1103515245 * iRec129[1] + 12345;
			float fTemp168 = float(iRec129[0]);
			fRec126[0] = fRec126[1] * float(1 - iTemp167) + 4.656613e-10f * fTemp168 * float(iTemp167);
			fRec125[0] = 0.0f - fConst248 * (fConst247 * fRec125[1] - (fRec126[0] + fRec126[1]));
			fRec124[0] = 0.0f - fConst248 * (fConst247 * fRec124[1] - (fRec125[0] + fRec125[1]));
			fRec123[0] = 0.0f - fConst248 * (fConst247 * fRec123[1] - (fRec124[0] + fRec124[1]));
			fRec122[0] = 0.0f - fConst248 * (fConst247 * fRec122[1] - (fRec123[0] + fRec123[1]));
			fRec121[0] = 0.0f - fConst248 * (fConst247 * fRec121[1] - (fRec122[0] + fRec122[1]));
			fRec103[0] = 0.3f * fRec121[0] * float(fRec118[0] > 0.0f) * std::max<float>(0.0f, std::min<float>(1.0f, std::sin(6.2831855f * (fTemp166 + fTemp165 - (float(int(fTemp166)) + float(int(fTemp165))))))) * (ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec113[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec104[0]), 65535))]) - (fRec103[2] * ((fTemp153 + -1.4142135f) / fTemp152 + 1.0f) + 2.0f * fRec103[1] * (1.0f - 1.0f / fTemp155)) / fTemp154;
			fRec101[0] = (fRec103[1] * (0.0f - 2.0f / fTemp155) + fRec103[0] / fTemp155 + fRec103[2] / fTemp155) / fTemp154 - (fRec101[2] * ((fTemp150 + -1.4142135f) / fTemp149 + 1.0f) + 2.0f * fRec101[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp149))) / fTemp151;
			fRec130[0] = fSlow167 + fConst2 * fRec130[1];
			fRec131[0] = fSlow168 + fConst2 * fRec131[1];
			float fTemp169 = fSlow186 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow185 : fSlow184) : ((iTemp140) ? fSlow183 : fSlow182)) : ((iTemp136) ? ((iTemp138) ? fSlow181 : fSlow180) : ((iTemp137) ? fSlow179 : fSlow178))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow177 : fSlow176) : ((iTemp133) ? fSlow175 : fSlow174)) : ((iTemp129) ? ((iTemp131) ? fSlow173 : fSlow172) : ((iTemp130) ? fSlow171 : fSlow170))));
			fVec3[0] = fTemp169;
			int iTemp170 = int(fTemp169);
			fRec132[0] = ((iTemp170) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow202 : fSlow201) : ((iTemp140) ? fSlow200 : fSlow199)) : ((iTemp136) ? ((iTemp138) ? fSlow198 : fSlow197) : ((iTemp137) ? fSlow196 : fSlow195))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow194 : fSlow193) : ((iTemp133) ? fSlow192 : fSlow191)) : ((iTemp129) ? ((iTemp131) ? fSlow190 : fSlow189) : ((iTemp130) ? fSlow188 : fSlow187)))) : fRec132[1]);
			fRec133[0] = ((iTemp170) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow218 : fSlow217) : ((iTemp140) ? fSlow216 : fSlow215)) : ((iTemp136) ? ((iTemp138) ? fSlow214 : fSlow213) : ((iTemp137) ? fSlow212 : fSlow211))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow210 : fSlow209) : ((iTemp133) ? fSlow208 : fSlow207)) : ((iTemp129) ? ((iTemp131) ? fSlow206 : fSlow205) : ((iTemp130) ? fSlow204 : fSlow203)))) : fRec133[1]);
			fRec134[0] = fSlow219 + fConst2 * fRec134[1];
			float fTemp171 = std::tan(fConst240 * fRec134[0]);
			float fTemp172 = 1.0f / fTemp171;
			float fTemp173 = (fTemp172 + 1.4142135f) / fTemp171 + 1.0f;
			fRec136[0] = fSlow220 + fConst2 * fRec136[1];
			float fTemp174 = std::tan(fConst240 * fRec136[0]);
			float fTemp175 = 1.0f / fTemp174;
			float fTemp176 = (fTemp175 + 1.4142135f) / fTemp174 + 1.0f;
			float fTemp177 = mydsp_faustpower2_f(fTemp174);
			fRec139[0] = fSlow221 + fConst2 * fRec139[1];
			fRec140[0] = ((iTemp170) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow237 : fSlow236) : ((iTemp140) ? fSlow235 : fSlow234)) : ((iTemp136) ? ((iTemp138) ? fSlow233 : fSlow232) : ((iTemp137) ? fSlow231 : fSlow230))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow229 : fSlow228) : ((iTemp133) ? fSlow227 : fSlow226)) : ((iTemp129) ? ((iTemp131) ? fSlow225 : fSlow224) : ((iTemp130) ? fSlow223 : fSlow222)))) : fRec140[1]);
			fRec141[0] = fSlow238 + fConst2 * fRec141[1];
			fRec143[0] = fSlow239 + fConst2 * fRec143[1];
			fRec142[0] = std::max<float>(fRec142[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst0 * fRec143[0])), fTemp169);
			fRec144[0] = fSlow240 + fConst2 * fRec144[1];
			fRec146[0] = fSlow241 + fConst2 * fRec146[1];
			fRec147[0] = fSlow242 + fConst2 * fRec147[1];
			fRec149[0] = fSlow243 + fConst2 * fRec149[1];
			float fTemp178 = fRec148[1] + fConst4 * fRec149[0];
			fRec148[0] = fTemp178 - std::floor(fTemp178);
			float fTemp179 = fRec148[0] + fRec147[0];
			float fTemp180 = float(int(fTemp179));
			float fTemp181 = fTemp179 - fTemp180;
			fRec150[0] = fSlow249 + fConst2 * fRec150[1];
			fRec151[0] = fSlow251 + fConst2 * fRec151[1];
			fRec145[0] = ((iTemp170) ? std::max<float>(6e+01f, fRec151[0] * (fSlow250 * fRec150[0] * (fSlow248 * std::sin(6.2831855f * fTemp181) + fSlow247 * (1.0f - 4.0f * std::fabs(fTemp179 + (-0.5f - fTemp180))) + fSlow246 * (2.0f * fTemp181 + -1.0f) + fSlow245 * (float(fTemp181 < 0.5f) - float(fTemp181 >= 0.5f))) + 1.0f) * (fRec140[0] * fRec146[0] + 1.0f)) : fRec145[1]);
			float fTemp182 = std::max<float>(2e+01f, fRec145[0] * std::pow(2.0f, 0.083333336f * fRec144[0] * fRec142[0]));
			float fTemp183 = std::max<float>(0.0001f, (0.043f * fTemp182 + 0.0014f * std::pow(fTemp182, 1.5f)) * std::max<float>(0.01f, std::min<float>(3.0f, std::max<float>(0.2f, fRec141[0] * (fRec140[0] * fRec139[0] + 1.0f)))));
			iRec152[0] = ((fTemp169 > fVec3[1]) ? 0 : iRec152[1]) + 1;
			float fTemp184 = float(iRec152[0]);
			fRec153[0] = fSlow252 + fConst2 * fRec153[1];
			float fTemp185 = fRec138[1] + fConst4 * fTemp182 * (fConst4 * fRec153[0] * fTemp184 * fTemp183 + 1.0f);
			fRec138[0] = fTemp185 - std::floor(fTemp185);
			fRec155[0] = fSlow253 + fConst2 * fRec155[1];
			float fTemp186 = std::min<float>(0.999f, std::max<float>(0.0f, fRec155[0]));
			fRec154[0] = fTemp186 * fRec154[1] + (1.0f - fTemp186) * std::exp(0.0f - fConst4 * fTemp184 * fTemp183);
			fRec137[0] = fRec154[0] * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec138[0]), 65535))] - (fRec137[2] * ((fTemp175 + -1.4142135f) / fTemp174 + 1.0f) + 2.0f * fRec137[1] * (1.0f - 1.0f / fTemp177)) / fTemp176;
			fRec135[0] = (fRec137[1] * (0.0f - 2.0f / fTemp177) + fRec137[0] / fTemp177 + fRec137[2] / fTemp177) / fTemp176 - (fRec135[2] * ((fTemp172 + -1.4142135f) / fTemp171 + 1.0f) + 2.0f * fRec135[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp171))) / fTemp173;
			fRec156[0] = fSlow254 + fConst2 * fRec156[1];
			fRec157[0] = fSlow255 + fConst2 * fRec157[1];
			fRec158[0] = fSlow257 + fConst2 * fRec158[1];
			float fTemp187 = std::tan(fConst240 * fRec158[0]);
			float fTemp188 = 1.0f / fTemp187;
			float fTemp189 = (fTemp188 + 1.4142135f) / fTemp187 + 1.0f;
			float fTemp190 = fSlow274 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow273 : fSlow272) : ((iTemp140) ? fSlow271 : fSlow270)) : ((iTemp136) ? ((iTemp138) ? fSlow269 : fSlow268) : ((iTemp137) ? fSlow267 : fSlow266))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow265 : fSlow264) : ((iTemp133) ? fSlow263 : fSlow262)) : ((iTemp129) ? ((iTemp131) ? fSlow261 : fSlow260) : ((iTemp130) ? fSlow259 : fSlow258))));
			int iTemp191 = int(fTemp190);
			fRec159[0] = ((iTemp191) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow290 : fSlow289) : ((iTemp140) ? fSlow288 : fSlow287)) : ((iTemp136) ? ((iTemp138) ? fSlow286 : fSlow285) : ((iTemp137) ? fSlow284 : fSlow283))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow282 : fSlow281) : ((iTemp133) ? fSlow280 : fSlow279)) : ((iTemp129) ? ((iTemp131) ? fSlow278 : fSlow277) : ((iTemp130) ? fSlow276 : fSlow275)))) : fRec159[1]);
			float fTemp192 = 0.7f * fRec159[0] + 0.3f;
			fRec160[0] = ((iTemp191) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow306 : fSlow305) : ((iTemp140) ? fSlow304 : fSlow303)) : ((iTemp136) ? ((iTemp138) ? fSlow302 : fSlow301) : ((iTemp137) ? fSlow300 : fSlow299))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow298 : fSlow297) : ((iTemp133) ? fSlow296 : fSlow295)) : ((iTemp129) ? ((iTemp131) ? fSlow294 : fSlow293) : ((iTemp130) ? fSlow292 : fSlow291)))) : fRec160[1]);
			float fTemp193 = 0.35f * fRec160[0] + 1.0f;
			fRec162[0] = fSlow307 + fConst2 * fRec162[1];
			fRec163[0] = ((iTemp191) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow323 : fSlow322) : ((iTemp140) ? fSlow321 : fSlow320)) : ((iTemp136) ? ((iTemp138) ? fSlow319 : fSlow318) : ((iTemp137) ? fSlow317 : fSlow316))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow315 : fSlow314) : ((iTemp133) ? fSlow313 : fSlow312)) : ((iTemp129) ? ((iTemp131) ? fSlow311 : fSlow310) : ((iTemp130) ? fSlow309 : fSlow308)))) : fRec163[1]);
			fRec164[0] = fSlow324 + fConst2 * fRec164[1];
			float fTemp194 = std::tan(fConst240 * std::min<float>(1.6e+04f, std::max<float>(5e+02f, fRec164[0] * (fRec163[0] * fRec162[0] + 1.0f))));
			float fTemp195 = 1.0f / fTemp194;
			float fTemp196 = (fTemp195 + 0.76536685f) / fTemp194 + 1.0f;
			float fTemp197 = mydsp_faustpower2_f(fTemp194);
			float fTemp198 = 1.0f - 1.0f / fTemp197;
			float fTemp199 = (fTemp195 + 1.847759f) / fTemp194 + 1.0f;
			float fTemp200 = 4.656613e-10f * fTemp168;
			fRec166[0] = fTemp200 - (fRec166[2] * ((fTemp195 + -1.847759f) / fTemp194 + 1.0f) + 2.0f * fRec166[1] * fTemp198) / fTemp199;
			float fTemp201 = 0.0f - 2.0f / fTemp197;
			fRec165[0] = (fRec166[1] * fTemp201 + fRec166[0] / fTemp197 + fRec166[2] / fTemp197) / fTemp199 - (fRec165[2] * ((fTemp195 + -0.76536685f) / fTemp194 + 1.0f) + 2.0f * fTemp198 * fRec165[1]) / fTemp196;
			fRec161[0] = (fTemp201 * fRec165[1] + fRec165[0] / fTemp197 + fRec165[2] / fTemp197) / fTemp196 - (fRec161[2] * ((fTemp188 + -1.4142135f) / fTemp187 + 1.0f) + 2.0f * fRec161[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp187))) / fTemp189;
			float fTemp202 = fRec161[2] + fRec161[0] + 2.0f * fRec161[1];
			fRec167[0] = fSlow325 + fConst2 * fRec167[1];
			float fTemp203 = fSlow342 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow341 : fSlow340) : ((iTemp140) ? fSlow339 : fSlow338)) : ((iTemp136) ? ((iTemp138) ? fSlow337 : fSlow336) : ((iTemp137) ? fSlow335 : fSlow334))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow333 : fSlow332) : ((iTemp133) ? fSlow331 : fSlow330)) : ((iTemp129) ? ((iTemp131) ? fSlow329 : fSlow328) : ((iTemp130) ? fSlow327 : fSlow326))));
			fRec168[0] = std::max<float>(fConst249 * fRec168[1], fTemp203);
			float fTemp204 = 1.0f - fRec168[0];
			fRec170[0] = fSlow343 + fConst2 * fRec170[1];
			fRec171[0] = fSlow344 + fConst2 * fRec171[1];
			fRec169[0] = std::max<float>(fRec169[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.8f, std::max<float>(0.01f, fRec171[0] * (fRec163[0] * fRec170[0] + 1.0f))))), fTemp190);
			float fTemp205 = fRec169[0] * fTemp204 * fRec167[0] * fTemp202 * fTemp193 * fTemp192;
			float fTemp206 = fTemp205 / fTemp189;
			float fTemp207 = std::fabs(fTemp206);
			fRec172[0] = fSlow345 + fConst2 * fRec172[1];
			fRec173[0] = fSlow346 + fConst2 * fRec173[1];
			int iTemp208 = int(fTemp203);
			fRec175[0] = ((iTemp208) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow362 : fSlow361) : ((iTemp140) ? fSlow360 : fSlow359)) : ((iTemp136) ? ((iTemp138) ? fSlow358 : fSlow357) : ((iTemp137) ? fSlow356 : fSlow355))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow354 : fSlow353) : ((iTemp133) ? fSlow352 : fSlow351)) : ((iTemp129) ? ((iTemp131) ? fSlow350 : fSlow349) : ((iTemp130) ? fSlow348 : fSlow347)))) : fRec175[1]);
			fRec176[0] = ((iTemp208) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow378 : fSlow377) : ((iTemp140) ? fSlow376 : fSlow375)) : ((iTemp136) ? ((iTemp138) ? fSlow374 : fSlow373) : ((iTemp137) ? fSlow372 : fSlow371))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow370 : fSlow369) : ((iTemp133) ? fSlow368 : fSlow367)) : ((iTemp129) ? ((iTemp131) ? fSlow366 : fSlow365) : ((iTemp130) ? fSlow364 : fSlow363)))) : fRec176[1]);
			fRec178[0] = fSlow379 + fConst2 * fRec178[1];
			float fTemp209 = std::tan(fConst240 * fRec178[0]);
			float fTemp210 = 1.0f / fTemp209;
			float fTemp211 = (fTemp210 + 1.4142135f) / fTemp209 + 1.0f;
			fRec180[0] = fSlow380 + fConst2 * fRec180[1];
			fRec181[0] = ((iTemp208) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow396 : fSlow395) : ((iTemp140) ? fSlow394 : fSlow393)) : ((iTemp136) ? ((iTemp138) ? fSlow392 : fSlow391) : ((iTemp137) ? fSlow390 : fSlow389))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow388 : fSlow387) : ((iTemp133) ? fSlow386 : fSlow385)) : ((iTemp129) ? ((iTemp131) ? fSlow384 : fSlow383) : ((iTemp130) ? fSlow382 : fSlow381)))) : fRec181[1]);
			fRec182[0] = fSlow397 + fConst2 * fRec182[1];
			float fTemp212 = std::tan(fConst240 * std::min<float>(1.6e+04f, std::max<float>(5e+02f, fRec182[0] * (fRec181[0] * fRec180[0] + 1.0f))));
			float fTemp213 = 1.0f / fTemp212;
			float fTemp214 = (fTemp213 + 1.4142135f) / fTemp212 + 1.0f;
			float fTemp215 = mydsp_faustpower2_f(fTemp212);
			fRec183[0] = fTemp200 - (fRec183[2] * ((fTemp213 + -1.4142135f) / fTemp212 + 1.0f) + 2.0f * fRec183[1] * (1.0f - 1.0f / fTemp215)) / fTemp214;
			fRec179[0] = (fRec183[1] * (0.0f - 2.0f / fTemp215) + fRec183[0] / fTemp215 + fRec183[2] / fTemp215) / fTemp214 - (fRec179[2] * ((fTemp210 + -1.4142135f) / fTemp209 + 1.0f) + 2.0f * fRec179[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp209))) / fTemp211;
			float fTemp216 = (fRec179[2] + fRec179[0] + 2.0f * fRec179[1]) / fTemp211;
			fRec184[0] = fConst283 + (fRec184[1] - std::floor(fConst283 + fRec184[1]));
			fRec185[0] = fConst284 + (fRec185[1] - std::floor(fConst284 + fRec185[1]));
			fRec186[0] = fConst285 + (fRec186[1] - std::floor(fConst285 + fRec186[1]));
			fRec187[0] = fConst286 + (fRec187[1] - std::floor(fConst286 + fRec187[1]));
			fRec188[0] = fConst287 + (fRec188[1] - std::floor(fConst287 + fRec188[1]));
			fRec189[0] = fConst288 + (fRec189[1] - std::floor(fConst288 + fRec189[1]));
			float fTemp217 = ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec189[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec188[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec187[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec186[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec185[0]), 65535))] + ftbl0mydspSIG0[std::max<int>(0, std::min<int>(int(65536.0f * fRec184[0]), 65535))];
			float fTemp218 = 0.16666667f * fTemp217 + fTemp216;
			fRec177[0] = fTemp218 - fConst282 * (fConst281 * fRec177[1] + fConst280 * fRec177[2] + fConst278 * fRec177[3] + fConst274 * fRec177[4]);
			fRec190[0] = fTemp218 - fConst308 * (fConst307 * fRec190[1] + fConst306 * fRec190[2] + fConst304 * fRec190[3] + fConst301 * fRec190[4]);
			fRec191[0] = std::max<float>(fConst311 * fRec191[1], 0.0f);
			fRec193[0] = fSlow398 + fConst2 * fRec193[1];
			fRec194[0] = fSlow399 + fConst2 * fRec194[1];
			fRec192[0] = std::max<float>(fRec192[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst0 * std::min<float>(0.35f, std::max<float>(0.008f, fRec194[0] * (fRec181[0] * fRec193[0] + 1.0f))))), fTemp203);
			float fTemp219 = fRec192[0] * (1.0f - fRec191[0]) * (0.108333334f * fTemp217 + 0.55f * fTemp216 + fConst310 * (fConst308 * (fConst309 * fRec190[2] + fConst298 * fRec190[0] + fConst298 * fRec190[4]) + fConst282 * (fConst289 * fRec177[2] + fConst269 * fRec177[0] + fConst269 * fRec177[4])) * (0.2f * fRec176[0] + 1.0f)) * (0.65f * fRec176[0] + 1.0f) * (0.65f * fRec175[0] + 0.35f);
			fRec174[0] = fTemp219 - fConst257 * (fConst255 * fRec174[2] + fConst253 * fRec174[1]);
			fRec195[0] = fSlow400 + fConst2 * fRec195[1];
			float fTemp220 = fTemp219 + fConst313 * fRec195[0] * (fConst252 * fRec174[0] + fConst312 * fRec174[1] + fConst252 * fRec174[2]);
			fRec196[0] = fSlow401 + fConst2 * fRec196[1];
			float fTemp221 = fRec196[0] * fTemp220;
			float fTemp222 = std::fabs(fTemp221);
			fRec197[0] = fSlow402 + fConst2 * fRec197[1];
			fRec198[0] = fSlow403 + fConst2 * fRec198[1];
			fRec199[0] = fSlow404 + fConst2 * fRec199[1];
			fRec201[0] = fSlow405 + fConst2 * fRec201[1];
			float fTemp223 = std::tan(fConst240 * fRec201[0]);
			float fTemp224 = 1.0f / fTemp223;
			float fTemp225 = (fTemp224 + 1.4142135f) / fTemp223 + 1.0f;
			fRec203[0] = fSlow406 + fConst2 * fRec203[1];
			float fTemp226 = fSlow423 * fTemp142 * ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow422 : fSlow421) : ((iTemp140) ? fSlow420 : fSlow419)) : ((iTemp136) ? ((iTemp138) ? fSlow418 : fSlow417) : ((iTemp137) ? fSlow416 : fSlow415))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow414 : fSlow413) : ((iTemp133) ? fSlow412 : fSlow411)) : ((iTemp129) ? ((iTemp131) ? fSlow410 : fSlow409) : ((iTemp130) ? fSlow408 : fSlow407))));
			int iTemp227 = int(fTemp226);
			fRec204[0] = ((iTemp227) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow439 : fSlow438) : ((iTemp140) ? fSlow437 : fSlow436)) : ((iTemp136) ? ((iTemp138) ? fSlow435 : fSlow434) : ((iTemp137) ? fSlow433 : fSlow432))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow431 : fSlow430) : ((iTemp133) ? fSlow429 : fSlow428)) : ((iTemp129) ? ((iTemp131) ? fSlow427 : fSlow426) : ((iTemp130) ? fSlow425 : fSlow424)))) : fRec204[1]);
			fRec207[0] = std::max<float>(fConst324 * fRec207[1], fTemp226);
			fRec206[0] = 4.656613e-10f * fRec207[0] * fTemp168 - fConst323 * (fConst322 * fRec206[2] + fConst320 * fRec206[1]);
			fRec205[0] = fConst323 * (fConst319 * fRec206[0] + fConst325 * fRec206[1] + fConst319 * fRec206[2]) - fConst316 * (fConst315 * fRec205[2] + fConst314 * fRec205[1]);
			fRec208[0] = fSlow440 + fConst2 * fRec208[1];
			fRec211[0] = fSlow441 + fConst2 * fRec211[1];
			fRec212[0] = ((iTemp227) ? ((iTemp127) ? ((iTemp135) ? ((iTemp139) ? ((iTemp141) ? fSlow457 : fSlow456) : ((iTemp140) ? fSlow455 : fSlow454)) : ((iTemp136) ? ((iTemp138) ? fSlow453 : fSlow452) : ((iTemp137) ? fSlow451 : fSlow450))) : ((iTemp128) ? ((iTemp132) ? ((iTemp134) ? fSlow449 : fSlow448) : ((iTemp133) ? fSlow447 : fSlow446)) : ((iTemp129) ? ((iTemp131) ? fSlow445 : fSlow444) : ((iTemp130) ? fSlow443 : fSlow442)))) : fRec212[1]);
			fRec213[0] = fSlow458 + fConst2 * fRec213[1];
			float fTemp228 = fRec213[0] * std::max<float>(0.4f, fRec212[0] * fRec211[0] + 1.0f);
			float fTemp229 = fRec210[1] + fConst4 * std::max<float>(4e+01f, 2.0f * fTemp228);
			fRec210[0] = fTemp229 - std::floor(fTemp229);
			fRec209[0] = ((iTemp227) ? fRec210[0] : fRec209[1]);
			fRec214[0] = fSlow459 + fConst2 * fRec214[1];
			fRec216[0] = fSlow460 + fConst2 * fRec216[1];
			fRec215[0] = std::max<float>(fRec215[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst242 * std::max<float>(1e+01f, 0.22f * fRec216[0]))), fTemp226);
			fRec220[0] = fSlow461 + fConst2 * fRec220[1];
			fRec219[0] = std::max<float>(fRec219[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst242 * fRec220[0])), fTemp226);
			fRec221[0] = fSlow462 + fConst2 * fRec221[1];
			float fTemp230 = fRec218[1] + fConst4 * std::max<float>(2e+01f, (fRec221[0] - fRec213[0]) * fRec219[0] + fTemp228);
			fRec218[0] = fTemp230 - std::floor(fTemp230);
			fRec217[0] = ((iTemp227) ? fRec218[0] : fRec217[1]);
			fRec223[0] = fSlow463 + fConst2 * fRec223[1];
			fRec222[0] = std::max<float>(fRec222[1] * std::exp(0.0f - 1.0f / std::max<float>(1.0f, fConst242 * fRec216[0] * std::max<float>(0.3f, fRec212[0] * fRec223[0] + 1.0f))), fTemp226);
			fRec224[0] = std::max<float>(fConst326 * fRec224[1], fTemp226);
			float fTemp231 = std::max<float>(-1.0f, std::min<float>(1.0f, ((1.0f - fRec224[0]) * (fRec222[0] * std::sin(6.2831855f * (fRec218[0] + (1.0f - (fRec217[0] + float(int(fRec218[0] + (1.0f - fRec217[0]))))))) + fRec215[0] * fRec214[0] * std::sin(6.2831855f * (fRec210[0] + (1.0f - (fRec209[0] + float(int(fRec210[0] + (1.0f - fRec209[0])))))))) + fConst316 * fRec208[0] * (fRec205[2] + fRec205[0] + 2.0f * fRec205[1])) * (0.5f * fRec204[0] + 0.22f) * (0.22f * fRec203[0] + 0.34f)));
			fRec202[0] = fTemp231 * (1.0f - 0.22f * mydsp_faustpower2_f(fTemp231)) - (fRec202[2] * ((fTemp224 + -1.4142135f) / fTemp223 + 1.0f) + 2.0f * fRec202[1] * (1.0f - 1.0f / mydsp_faustpower2_f(fTemp223))) / fTemp225;
			float fTemp232 = (fRec202[2] + fRec202[0] + 2.0f * fRec202[1]) / fTemp225;
			fVec4[0] = fTemp232;
			fRec200[0] = 0.995f * fRec200[1] + 0.88f * (fTemp232 - fVec4[1]);
			float fTemp233 = fRec200[0] * fRec199[0] + fRec198[0] * fRec197[0] * (fTemp221 * float(fTemp222 < 1.0f) * (1.0f - 0.33333334f * mydsp_faustpower2_f(fRec196[0]) * mydsp_faustpower2_f(fTemp220)) + 0.6666667f * float(fTemp222 >= 1.0f) * (float(fTemp221 >= 0.0f) - float(fTemp221 < 0.0f))) + fRec173[0] * fRec172[0] * (fTemp205 * float(fTemp207 < 1.0f) * (1.0f - 0.33333334f * (mydsp_faustpower2_f(fRec169[0]) * mydsp_faustpower2_f(fTemp204) * mydsp_faustpower2_f(fRec167[0]) * mydsp_faustpower2_f(fTemp202) * mydsp_faustpower2_f(fTemp193) * mydsp_faustpower2_f(fTemp192) / mydsp_faustpower2_f(fTemp189))) / fTemp189 + 0.6666667f * float(fTemp207 >= 1.0f) * (float(fTemp206 >= 0.0f) - float(fTemp206 < 0.0f))) + fSlow256 * fRec157[0] * tanhf(fRec156[0] * (fRec135[2] + fRec135[0] + 2.0f * fRec135[1]) / fTemp173) * (0.3f * fRec133[0] + 1.0f) * (0.7f * fRec132[0] + 0.3f) + fSlow169 * fRec131[0] * tanhf(fRec130[0] * (fRec101[2] + fRec101[0] + 2.0f * fRec101[1]) / fTemp151) * (0.25f * fRec99[0] + 1.0f) * (0.7f * fRec98[0] + 0.3f) + fRec97[0] * tanhf(fRec96[0] * (fRec79[2] + fRec79[0] + 2.0f * fRec79[1]) / fTemp122) + fRec77[0] * fRec76[0] * (fTemp70 * (fRec75[0] / fTemp119 + fRec74[0] * fTemp112 / fTemp111 + fRec73[0] * fTemp101 / fTemp100 + fRec72[0] * fTemp94 / fTemp92 + fRec68[0] * fTemp67 / fTemp64) + fRec75[2] * (0.0f - fTemp70 / fTemp119) + fRec74[2] * (0.0f - fTemp70 * fTemp112 / fTemp111) + fRec73[2] * (0.0f - fTemp70 * fTemp101 / fTemp100) + fRec72[2] * (0.0f - fTemp70 * fTemp94 / fTemp92) + fRec68[2] * (0.0f - fTemp70 * fTemp67 / fTemp64));
			fRec225[0] = fSlow464 + fConst2 * fRec225[1];
			fRec226[0] = fSlow465 + fConst2 * fRec226[1];
			float fTemp234 = fRec226[0] * fRec225[0] * fTemp233;
			float fTemp235 = std::fabs(fTemp234);
			float fTemp236 = fTemp234 * float(fTemp235 < 1.0f) * (1.0f - 0.33333334f * mydsp_faustpower2_f(fRec226[0]) * mydsp_faustpower2_f(fRec225[0]) * mydsp_faustpower2_f(fTemp233)) + 0.6666667f * float(fTemp235 >= 1.0f) * (float(fTemp234 >= 0.0f) - float(fTemp234 < 0.0f));
			float fTemp237 = std::fabs(0.9f * fTemp236);
			float fTemp238 = ((fTemp237 > fRec60[1]) ? fConst328 : fConst327);
			fRec60[0] = fTemp237 * (1.0f - fTemp238) + fRec60[1] * fTemp238;
			fRec59[0] = fConst329 * (0.0f - 0.75f * std::max<float>(2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec60[0])) + 6.0f, 0.0f)) + fConst239 * fRec59[1];
			float fTemp239 = fTemp236 * std::pow(1e+01f, 0.05f * fRec59[0]);
			fVec5[0] = fTemp239;
			fRec58[0] = 0.995f * fRec58[1] + 0.9f * (fTemp239 - fVec5[1]);
			float fTemp240 = fSlow466 * fRec58[0];
			fRec57[0] = fTemp240 - fConst238 * (fConst237 * fRec57[2] + fConst236 * fRec57[1]);
			fRec56[0] = fConst238 * (fConst331 * fRec57[0] + fConst332 * fRec57[1] + fConst331 * fRec57[2]) - fConst235 * (fConst234 * fRec56[2] + fConst233 * fRec56[1]);
			fRec55[0] = fConst235 * (fConst333 * fRec56[0] + fConst334 * fRec56[1] + fConst333 * fRec56[2]) - fConst232 * (fConst231 * fRec55[2] + fConst229 * fRec55[1]);
			float fTemp241 = fConst232 * (fConst335 * fRec55[0] + fConst336 * fRec55[1] + fConst335 * fRec55[2]);
			fRec54[0] = fTemp241 - fConst225 * (fConst224 * fRec54[2] + fConst223 * fRec54[1]);
			fRec53[0] = fConst225 * (fConst338 * fRec54[0] + fConst339 * fRec54[1] + fConst338 * fRec54[2]) - fConst222 * (fConst221 * fRec53[2] + fConst220 * fRec53[1]);
			fRec52[0] = fConst222 * (fConst340 * fRec53[0] + fConst341 * fRec53[1] + fConst340 * fRec53[2]) - fConst219 * (fConst218 * fRec52[2] + fConst216 * fRec52[1]);
			float fTemp242 = fConst219 * (fConst342 * fRec52[0] + fConst343 * fRec52[1] + fConst342 * fRec52[2]);
			fRec51[0] = fTemp242 - fConst212 * (fConst211 * fRec51[2] + fConst210 * fRec51[1]);
			fRec50[0] = fConst212 * (fConst345 * fRec51[0] + fConst346 * fRec51[1] + fConst345 * fRec51[2]) - fConst209 * (fConst208 * fRec50[2] + fConst207 * fRec50[1]);
			fRec49[0] = fConst209 * (fConst347 * fRec50[0] + fConst348 * fRec50[1] + fConst347 * fRec50[2]) - fConst206 * (fConst205 * fRec49[2] + fConst203 * fRec49[1]);
			float fTemp243 = fConst206 * (fConst349 * fRec49[0] + fConst350 * fRec49[1] + fConst349 * fRec49[2]);
			fRec48[0] = fTemp243 - fConst199 * (fConst198 * fRec48[2] + fConst197 * fRec48[1]);
			fRec47[0] = fConst199 * (fConst352 * fRec48[0] + fConst353 * fRec48[1] + fConst352 * fRec48[2]) - fConst196 * (fConst195 * fRec47[2] + fConst194 * fRec47[1]);
			fRec46[0] = fConst196 * (fConst354 * fRec47[0] + fConst355 * fRec47[1] + fConst354 * fRec47[2]) - fConst193 * (fConst192 * fRec46[2] + fConst190 * fRec46[1]);
			float fTemp244 = fConst193 * (fConst356 * fRec46[0] + fConst357 * fRec46[1] + fConst356 * fRec46[2]);
			fRec45[0] = fTemp244 - fConst186 * (fConst185 * fRec45[2] + fConst184 * fRec45[1]);
			fRec44[0] = fConst186 * (fConst359 * fRec45[0] + fConst360 * fRec45[1] + fConst359 * fRec45[2]) - fConst183 * (fConst182 * fRec44[2] + fConst181 * fRec44[1]);
			fRec43[0] = fConst183 * (fConst361 * fRec44[0] + fConst362 * fRec44[1] + fConst361 * fRec44[2]) - fConst180 * (fConst179 * fRec43[2] + fConst177 * fRec43[1]);
			float fTemp245 = fConst180 * (fConst363 * fRec43[0] + fConst364 * fRec43[1] + fConst363 * fRec43[2]);
			fRec42[0] = fTemp245 - fConst173 * (fConst172 * fRec42[2] + fConst171 * fRec42[1]);
			fRec41[0] = fConst173 * (fConst366 * fRec42[0] + fConst367 * fRec42[1] + fConst366 * fRec42[2]) - fConst170 * (fConst169 * fRec41[2] + fConst168 * fRec41[1]);
			fRec40[0] = fConst170 * (fConst368 * fRec41[0] + fConst369 * fRec41[1] + fConst368 * fRec41[2]) - fConst167 * (fConst166 * fRec40[2] + fConst164 * fRec40[1]);
			float fTemp246 = fConst167 * (fConst370 * fRec40[0] + fConst371 * fRec40[1] + fConst370 * fRec40[2]);
			fRec39[0] = fTemp246 - fConst160 * (fConst159 * fRec39[2] + fConst158 * fRec39[1]);
			fRec38[0] = fConst160 * (fConst373 * fRec39[0] + fConst374 * fRec39[1] + fConst373 * fRec39[2]) - fConst157 * (fConst156 * fRec38[2] + fConst155 * fRec38[1]);
			fRec37[0] = fConst157 * (fConst375 * fRec38[0] + fConst376 * fRec38[1] + fConst375 * fRec38[2]) - fConst154 * (fConst153 * fRec37[2] + fConst151 * fRec37[1]);
			float fTemp247 = fConst154 * (fConst377 * fRec37[0] + fConst378 * fRec37[1] + fConst377 * fRec37[2]);
			fRec36[0] = fTemp247 - fConst147 * (fConst146 * fRec36[2] + fConst145 * fRec36[1]);
			fRec35[0] = fConst147 * (fConst380 * fRec36[0] + fConst381 * fRec36[1] + fConst380 * fRec36[2]) - fConst144 * (fConst143 * fRec35[2] + fConst142 * fRec35[1]);
			fRec34[0] = fConst144 * (fConst382 * fRec35[0] + fConst383 * fRec35[1] + fConst382 * fRec35[2]) - fConst141 * (fConst140 * fRec34[2] + fConst138 * fRec34[1]);
			float fTemp248 = fConst141 * (fConst384 * fRec34[0] + fConst385 * fRec34[1] + fConst384 * fRec34[2]);
			fRec33[0] = fTemp248 - fConst134 * (fConst133 * fRec33[2] + fConst132 * fRec33[1]);
			fRec32[0] = fConst134 * (fConst387 * fRec33[0] + fConst388 * fRec33[1] + fConst387 * fRec33[2]) - fConst131 * (fConst130 * fRec32[2] + fConst129 * fRec32[1]);
			fRec31[0] = fConst131 * (fConst389 * fRec32[0] + fConst390 * fRec32[1] + fConst389 * fRec32[2]) - fConst128 * (fConst127 * fRec31[2] + fConst125 * fRec31[1]);
			float fTemp249 = fConst128 * (fConst391 * fRec31[0] + fConst392 * fRec31[1] + fConst391 * fRec31[2]);
			fRec30[0] = fTemp249 - fConst121 * (fConst120 * fRec30[2] + fConst119 * fRec30[1]);
			fRec29[0] = fConst121 * (fConst394 * fRec30[0] + fConst395 * fRec30[1] + fConst394 * fRec30[2]) - fConst118 * (fConst117 * fRec29[2] + fConst116 * fRec29[1]);
			fRec28[0] = fConst118 * (fConst396 * fRec29[0] + fConst397 * fRec29[1] + fConst396 * fRec29[2]) - fConst115 * (fConst114 * fRec28[2] + fConst112 * fRec28[1]);
			float fTemp250 = fConst115 * (fConst398 * fRec28[0] + fConst399 * fRec28[1] + fConst398 * fRec28[2]);
			fRec27[0] = fTemp250 - fConst108 * (fConst107 * fRec27[2] + fConst106 * fRec27[1]);
			fRec26[0] = fConst108 * (fConst401 * fRec27[0] + fConst402 * fRec27[1] + fConst401 * fRec27[2]) - fConst105 * (fConst104 * fRec26[2] + fConst103 * fRec26[1]);
			fRec25[0] = fConst105 * (fConst403 * fRec26[0] + fConst404 * fRec26[1] + fConst403 * fRec26[2]) - fConst102 * (fConst101 * fRec25[2] + fConst99 * fRec25[1]);
			float fTemp251 = fConst102 * (fConst405 * fRec25[0] + fConst406 * fRec25[1] + fConst405 * fRec25[2]);
			fRec24[0] = fTemp251 - fConst95 * (fConst94 * fRec24[2] + fConst93 * fRec24[1]);
			fRec23[0] = fConst95 * (fConst408 * fRec24[0] + fConst409 * fRec24[1] + fConst408 * fRec24[2]) - fConst92 * (fConst91 * fRec23[2] + fConst90 * fRec23[1]);
			fRec22[0] = fConst92 * (fConst410 * fRec23[0] + fConst411 * fRec23[1] + fConst410 * fRec23[2]) - fConst89 * (fConst88 * fRec22[2] + fConst86 * fRec22[1]);
			float fTemp252 = fConst89 * (fConst412 * fRec22[0] + fConst413 * fRec22[1] + fConst412 * fRec22[2]);
			fRec21[0] = fTemp252 - fConst82 * (fConst81 * fRec21[2] + fConst80 * fRec21[1]);
			fRec20[0] = fConst82 * (fConst415 * fRec21[0] + fConst416 * fRec21[1] + fConst415 * fRec21[2]) - fConst79 * (fConst78 * fRec20[2] + fConst77 * fRec20[1]);
			fRec19[0] = fConst79 * (fConst417 * fRec20[0] + fConst418 * fRec20[1] + fConst417 * fRec20[2]) - fConst76 * (fConst75 * fRec19[2] + fConst73 * fRec19[1]);
			float fTemp253 = fConst76 * (fConst419 * fRec19[0] + fConst420 * fRec19[1] + fConst419 * fRec19[2]);
			fRec18[0] = fTemp253 - fConst69 * (fConst68 * fRec18[2] + fConst67 * fRec18[1]);
			fRec17[0] = fConst69 * (fConst422 * fRec18[0] + fConst423 * fRec18[1] + fConst422 * fRec18[2]) - fConst66 * (fConst65 * fRec17[2] + fConst64 * fRec17[1]);
			fRec16[0] = fConst66 * (fConst424 * fRec17[0] + fConst425 * fRec17[1] + fConst424 * fRec17[2]) - fConst63 * (fConst62 * fRec16[2] + fConst60 * fRec16[1]);
			float fTemp254 = fConst63 * (fConst426 * fRec16[0] + fConst427 * fRec16[1] + fConst426 * fRec16[2]);
			fRec15[0] = fTemp254 - fConst56 * (fConst55 * fRec15[2] + fConst54 * fRec15[1]);
			fRec14[0] = fConst56 * (fConst429 * fRec15[0] + fConst430 * fRec15[1] + fConst429 * fRec15[2]) - fConst53 * (fConst52 * fRec14[2] + fConst51 * fRec14[1]);
			fRec13[0] = fConst53 * (fConst431 * fRec14[0] + fConst432 * fRec14[1] + fConst431 * fRec14[2]) - fConst50 * (fConst49 * fRec13[2] + fConst47 * fRec13[1]);
			float fTemp255 = fConst50 * (fConst433 * fRec13[0] + fConst434 * fRec13[1] + fConst433 * fRec13[2]);
			fRec12[0] = fTemp255 - fConst43 * (fConst42 * fRec12[2] + fConst41 * fRec12[1]);
			fRec11[0] = fConst43 * (fConst436 * fRec12[0] + fConst437 * fRec12[1] + fConst436 * fRec12[2]) - fConst40 * (fConst39 * fRec11[2] + fConst38 * fRec11[1]);
			fRec10[0] = fConst40 * (fConst438 * fRec11[0] + fConst439 * fRec11[1] + fConst438 * fRec11[2]) - fConst37 * (fConst36 * fRec10[2] + fConst34 * fRec10[1]);
			float fTemp256 = fConst37 * (fConst440 * fRec10[0] + fConst441 * fRec10[1] + fConst440 * fRec10[2]);
			fRec9[0] = fTemp256 - fConst30 * (fConst29 * fRec9[2] + fConst28 * fRec9[1]);
			fRec8[0] = fConst30 * (fConst443 * fRec9[0] + fConst444 * fRec9[1] + fConst443 * fRec9[2]) - fConst27 * (fConst26 * fRec8[2] + fConst25 * fRec8[1]);
			fRec7[0] = fConst27 * (fConst445 * fRec8[0] + fConst446 * fRec8[1] + fConst445 * fRec8[2]) - fConst24 * (fConst23 * fRec7[2] + fConst21 * fRec7[1]);
			float fTemp257 = fConst24 * (fConst447 * fRec7[0] + fConst448 * fRec7[1] + fConst447 * fRec7[2]);
			fRec6[0] = fTemp257 - fConst17 * (fConst16 * fRec6[2] + fConst15 * fRec6[1]);
			fRec5[0] = fConst17 * (fConst450 * fRec6[0] + fConst451 * fRec6[1] + fConst450 * fRec6[2]) - fConst14 * (fConst13 * fRec5[2] + fConst12 * fRec5[1]);
			fRec4[0] = fConst14 * (fConst452 * fRec5[0] + fConst453 * fRec5[1] + fConst452 * fRec5[2]) - fConst11 * (fConst10 * fRec4[2] + fConst8 * fRec4[1]);
			float fTemp258 = 1.0f - fTemp3;
			fRec2[0] = fTemp258 * std::fabs(fConst11 * (fConst454 * fRec4[0] + fConst455 * fRec4[1] + fConst454 * fRec4[2])) + fTemp3 * fRec2[1];
			fRec227[0] = fSlow467 + fConst2 * fRec227[1];
			fVbargraph0 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec2[0]))));
			fRec231[0] = fTemp257 - fConst464 * (fConst463 * fRec231[2] + fConst462 * fRec231[1]);
			fRec230[0] = fConst464 * (fConst466 * fRec231[0] + fConst467 * fRec231[1] + fConst466 * fRec231[2]) - fConst461 * (fConst460 * fRec230[2] + fConst459 * fRec230[1]);
			fRec229[0] = fConst461 * (fConst469 * fRec230[0] + fConst470 * fRec230[1] + fConst469 * fRec230[2]) - fConst458 * (fConst457 * fRec229[2] + fConst456 * fRec229[1]);
			fRec228[0] = fTemp258 * std::fabs(fConst458 * (fConst472 * fRec229[0] + fConst473 * fRec229[1] + fConst472 * fRec229[2])) + fTemp3 * fRec228[1];
			fVbargraph1 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec228[0]))));
			fRec235[0] = fTemp256 - fConst482 * (fConst481 * fRec235[2] + fConst480 * fRec235[1]);
			fRec234[0] = fConst482 * (fConst484 * fRec235[0] + fConst485 * fRec235[1] + fConst484 * fRec235[2]) - fConst479 * (fConst478 * fRec234[2] + fConst477 * fRec234[1]);
			fRec233[0] = fConst479 * (fConst487 * fRec234[0] + fConst488 * fRec234[1] + fConst487 * fRec234[2]) - fConst476 * (fConst475 * fRec233[2] + fConst474 * fRec233[1]);
			fRec232[0] = fTemp258 * std::fabs(fConst476 * (fConst490 * fRec233[0] + fConst491 * fRec233[1] + fConst490 * fRec233[2])) + fTemp3 * fRec232[1];
			fVbargraph2 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec232[0]))));
			fRec239[0] = fTemp255 - fConst500 * (fConst499 * fRec239[2] + fConst498 * fRec239[1]);
			fRec238[0] = fConst500 * (fConst502 * fRec239[0] + fConst503 * fRec239[1] + fConst502 * fRec239[2]) - fConst497 * (fConst496 * fRec238[2] + fConst495 * fRec238[1]);
			fRec237[0] = fConst497 * (fConst505 * fRec238[0] + fConst506 * fRec238[1] + fConst505 * fRec238[2]) - fConst494 * (fConst493 * fRec237[2] + fConst492 * fRec237[1]);
			fRec236[0] = fTemp258 * std::fabs(fConst494 * (fConst508 * fRec237[0] + fConst509 * fRec237[1] + fConst508 * fRec237[2])) + fTemp3 * fRec236[1];
			fVbargraph3 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec236[0]))));
			fRec243[0] = fTemp254 - fConst518 * (fConst517 * fRec243[2] + fConst516 * fRec243[1]);
			fRec242[0] = fConst518 * (fConst520 * fRec243[0] + fConst521 * fRec243[1] + fConst520 * fRec243[2]) - fConst515 * (fConst514 * fRec242[2] + fConst513 * fRec242[1]);
			fRec241[0] = fConst515 * (fConst523 * fRec242[0] + fConst524 * fRec242[1] + fConst523 * fRec242[2]) - fConst512 * (fConst511 * fRec241[2] + fConst510 * fRec241[1]);
			fRec240[0] = fTemp258 * std::fabs(fConst512 * (fConst526 * fRec241[0] + fConst527 * fRec241[1] + fConst526 * fRec241[2])) + fTemp3 * fRec240[1];
			fVbargraph4 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec240[0]))));
			fRec247[0] = fTemp253 - fConst536 * (fConst535 * fRec247[2] + fConst534 * fRec247[1]);
			fRec246[0] = fConst536 * (fConst538 * fRec247[0] + fConst539 * fRec247[1] + fConst538 * fRec247[2]) - fConst533 * (fConst532 * fRec246[2] + fConst531 * fRec246[1]);
			fRec245[0] = fConst533 * (fConst541 * fRec246[0] + fConst542 * fRec246[1] + fConst541 * fRec246[2]) - fConst530 * (fConst529 * fRec245[2] + fConst528 * fRec245[1]);
			fRec244[0] = fTemp258 * std::fabs(fConst530 * (fConst544 * fRec245[0] + fConst545 * fRec245[1] + fConst544 * fRec245[2])) + fTemp3 * fRec244[1];
			fVbargraph5 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec244[0]))));
			fRec251[0] = fTemp252 - fConst554 * (fConst553 * fRec251[2] + fConst552 * fRec251[1]);
			fRec250[0] = fConst554 * (fConst556 * fRec251[0] + fConst557 * fRec251[1] + fConst556 * fRec251[2]) - fConst551 * (fConst550 * fRec250[2] + fConst549 * fRec250[1]);
			fRec249[0] = fConst551 * (fConst559 * fRec250[0] + fConst560 * fRec250[1] + fConst559 * fRec250[2]) - fConst548 * (fConst547 * fRec249[2] + fConst546 * fRec249[1]);
			fRec248[0] = fTemp258 * std::fabs(fConst548 * (fConst562 * fRec249[0] + fConst563 * fRec249[1] + fConst562 * fRec249[2])) + fTemp3 * fRec248[1];
			fVbargraph6 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec248[0]))));
			fRec255[0] = fTemp251 - fConst572 * (fConst571 * fRec255[2] + fConst570 * fRec255[1]);
			fRec254[0] = fConst572 * (fConst574 * fRec255[0] + fConst575 * fRec255[1] + fConst574 * fRec255[2]) - fConst569 * (fConst568 * fRec254[2] + fConst567 * fRec254[1]);
			fRec253[0] = fConst569 * (fConst577 * fRec254[0] + fConst578 * fRec254[1] + fConst577 * fRec254[2]) - fConst566 * (fConst565 * fRec253[2] + fConst564 * fRec253[1]);
			fRec252[0] = fTemp258 * std::fabs(fConst566 * (fConst580 * fRec253[0] + fConst581 * fRec253[1] + fConst580 * fRec253[2])) + fTemp3 * fRec252[1];
			fVbargraph7 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec252[0]))));
			fRec259[0] = fTemp250 - fConst590 * (fConst589 * fRec259[2] + fConst588 * fRec259[1]);
			fRec258[0] = fConst590 * (fConst592 * fRec259[0] + fConst593 * fRec259[1] + fConst592 * fRec259[2]) - fConst587 * (fConst586 * fRec258[2] + fConst585 * fRec258[1]);
			fRec257[0] = fConst587 * (fConst595 * fRec258[0] + fConst596 * fRec258[1] + fConst595 * fRec258[2]) - fConst584 * (fConst583 * fRec257[2] + fConst582 * fRec257[1]);
			fRec256[0] = fTemp258 * std::fabs(fConst584 * (fConst598 * fRec257[0] + fConst599 * fRec257[1] + fConst598 * fRec257[2])) + fTemp3 * fRec256[1];
			fVbargraph8 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec256[0]))));
			fRec263[0] = fTemp249 - fConst608 * (fConst607 * fRec263[2] + fConst606 * fRec263[1]);
			fRec262[0] = fConst608 * (fConst610 * fRec263[0] + fConst611 * fRec263[1] + fConst610 * fRec263[2]) - fConst605 * (fConst604 * fRec262[2] + fConst603 * fRec262[1]);
			fRec261[0] = fConst605 * (fConst613 * fRec262[0] + fConst614 * fRec262[1] + fConst613 * fRec262[2]) - fConst602 * (fConst601 * fRec261[2] + fConst600 * fRec261[1]);
			fRec260[0] = fTemp258 * std::fabs(fConst602 * (fConst616 * fRec261[0] + fConst617 * fRec261[1] + fConst616 * fRec261[2])) + fTemp3 * fRec260[1];
			fVbargraph9 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec260[0]))));
			fRec267[0] = fTemp248 - fConst626 * (fConst625 * fRec267[2] + fConst624 * fRec267[1]);
			fRec266[0] = fConst626 * (fConst628 * fRec267[0] + fConst629 * fRec267[1] + fConst628 * fRec267[2]) - fConst623 * (fConst622 * fRec266[2] + fConst621 * fRec266[1]);
			fRec265[0] = fConst623 * (fConst631 * fRec266[0] + fConst632 * fRec266[1] + fConst631 * fRec266[2]) - fConst620 * (fConst619 * fRec265[2] + fConst618 * fRec265[1]);
			fRec264[0] = fTemp258 * std::fabs(fConst620 * (fConst634 * fRec265[0] + fConst635 * fRec265[1] + fConst634 * fRec265[2])) + fTemp3 * fRec264[1];
			fVbargraph10 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec264[0]))));
			fRec271[0] = fTemp247 - fConst644 * (fConst643 * fRec271[2] + fConst642 * fRec271[1]);
			fRec270[0] = fConst644 * (fConst646 * fRec271[0] + fConst647 * fRec271[1] + fConst646 * fRec271[2]) - fConst641 * (fConst640 * fRec270[2] + fConst639 * fRec270[1]);
			fRec269[0] = fConst641 * (fConst649 * fRec270[0] + fConst650 * fRec270[1] + fConst649 * fRec270[2]) - fConst638 * (fConst637 * fRec269[2] + fConst636 * fRec269[1]);
			fRec268[0] = fTemp258 * std::fabs(fConst638 * (fConst652 * fRec269[0] + fConst653 * fRec269[1] + fConst652 * fRec269[2])) + fTemp3 * fRec268[1];
			fVbargraph11 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec268[0]))));
			fRec275[0] = fTemp246 - fConst662 * (fConst661 * fRec275[2] + fConst660 * fRec275[1]);
			fRec274[0] = fConst662 * (fConst664 * fRec275[0] + fConst665 * fRec275[1] + fConst664 * fRec275[2]) - fConst659 * (fConst658 * fRec274[2] + fConst657 * fRec274[1]);
			fRec273[0] = fConst659 * (fConst667 * fRec274[0] + fConst668 * fRec274[1] + fConst667 * fRec274[2]) - fConst656 * (fConst655 * fRec273[2] + fConst654 * fRec273[1]);
			fRec272[0] = fTemp258 * std::fabs(fConst656 * (fConst670 * fRec273[0] + fConst671 * fRec273[1] + fConst670 * fRec273[2])) + fTemp3 * fRec272[1];
			fVbargraph12 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec272[0]))));
			fRec279[0] = fTemp245 - fConst680 * (fConst679 * fRec279[2] + fConst678 * fRec279[1]);
			fRec278[0] = fConst680 * (fConst682 * fRec279[0] + fConst683 * fRec279[1] + fConst682 * fRec279[2]) - fConst677 * (fConst676 * fRec278[2] + fConst675 * fRec278[1]);
			fRec277[0] = fConst677 * (fConst685 * fRec278[0] + fConst686 * fRec278[1] + fConst685 * fRec278[2]) - fConst674 * (fConst673 * fRec277[2] + fConst672 * fRec277[1]);
			fRec276[0] = fTemp258 * std::fabs(fConst674 * (fConst688 * fRec277[0] + fConst689 * fRec277[1] + fConst688 * fRec277[2])) + fTemp3 * fRec276[1];
			fVbargraph13 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec276[0]))));
			fRec283[0] = fTemp244 - fConst698 * (fConst697 * fRec283[2] + fConst696 * fRec283[1]);
			fRec282[0] = fConst698 * (fConst700 * fRec283[0] + fConst701 * fRec283[1] + fConst700 * fRec283[2]) - fConst695 * (fConst694 * fRec282[2] + fConst693 * fRec282[1]);
			fRec281[0] = fConst695 * (fConst703 * fRec282[0] + fConst704 * fRec282[1] + fConst703 * fRec282[2]) - fConst692 * (fConst691 * fRec281[2] + fConst690 * fRec281[1]);
			fRec280[0] = fTemp258 * std::fabs(fConst692 * (fConst706 * fRec281[0] + fConst707 * fRec281[1] + fConst706 * fRec281[2])) + fTemp3 * fRec280[1];
			fVbargraph14 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec280[0]))));
			fRec287[0] = fTemp243 - fConst716 * (fConst715 * fRec287[2] + fConst714 * fRec287[1]);
			fRec286[0] = fConst716 * (fConst718 * fRec287[0] + fConst719 * fRec287[1] + fConst718 * fRec287[2]) - fConst713 * (fConst712 * fRec286[2] + fConst711 * fRec286[1]);
			fRec285[0] = fConst713 * (fConst721 * fRec286[0] + fConst722 * fRec286[1] + fConst721 * fRec286[2]) - fConst710 * (fConst709 * fRec285[2] + fConst708 * fRec285[1]);
			fRec284[0] = fTemp258 * std::fabs(fConst710 * (fConst724 * fRec285[0] + fConst725 * fRec285[1] + fConst724 * fRec285[2])) + fTemp3 * fRec284[1];
			fVbargraph15 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec284[0]))));
			fRec291[0] = fTemp242 - fConst734 * (fConst733 * fRec291[2] + fConst732 * fRec291[1]);
			fRec290[0] = fConst734 * (fConst736 * fRec291[0] + fConst737 * fRec291[1] + fConst736 * fRec291[2]) - fConst731 * (fConst730 * fRec290[2] + fConst729 * fRec290[1]);
			fRec289[0] = fConst731 * (fConst739 * fRec290[0] + fConst740 * fRec290[1] + fConst739 * fRec290[2]) - fConst728 * (fConst727 * fRec289[2] + fConst726 * fRec289[1]);
			fRec288[0] = fTemp258 * std::fabs(fConst728 * (fConst742 * fRec289[0] + fConst743 * fRec289[1] + fConst742 * fRec289[2])) + fTemp3 * fRec288[1];
			fVbargraph16 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec288[0]))));
			fRec295[0] = fTemp241 - fConst752 * (fConst751 * fRec295[2] + fConst750 * fRec295[1]);
			fRec294[0] = fConst752 * (fConst754 * fRec295[0] + fConst755 * fRec295[1] + fConst754 * fRec295[2]) - fConst749 * (fConst748 * fRec294[2] + fConst747 * fRec294[1]);
			fRec293[0] = fConst749 * (fConst757 * fRec294[0] + fConst758 * fRec294[1] + fConst757 * fRec294[2]) - fConst746 * (fConst745 * fRec293[2] + fConst744 * fRec293[1]);
			fRec292[0] = fTemp258 * std::fabs(fConst746 * (fConst760 * fRec293[0] + fConst761 * fRec293[1] + fConst760 * fRec293[2])) + fTemp3 * fRec292[1];
			fVbargraph17 = FAUSTFLOAT(fRec227[0] + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec292[0]))));
			fRec299[0] = fTemp240 - fConst770 * (fConst769 * fRec299[2] + fConst768 * fRec299[1]);
			fRec298[0] = fConst770 * (fConst772 * fRec299[0] + fConst773 * fRec299[1] + fConst772 * fRec299[2]) - fConst767 * (fConst766 * fRec298[2] + fConst765 * fRec298[1]);
			fRec297[0] = fConst767 * (fConst775 * fRec298[0] + fConst776 * fRec298[1] + fConst775 * fRec298[2]) - fConst764 * (fConst763 * fRec297[2] + fConst762 * fRec297[1]);
			fRec296[0] = fTemp258 * std::fabs(fConst764 * (fConst778 * fRec297[0] + fConst779 * fRec297[1] + fConst778 * fRec297[2])) + fTemp3 * fRec296[1];
			fVbargraph18 = FAUSTFLOAT(2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(1.1920929e-07f, fRec296[0]))) + fRec227[0]);
			fRec300[0] = fSlow468 + fConst2 * fRec300[1];
			float fTemp259 = fRec300[0] * (fRec58[0] + 1e-09f * fHbargraph0);
			output0[i0] = FAUSTFLOAT(fTemp259);
			output1[i0] = FAUSTFLOAT(fTemp259);
			iVec0[1] = iVec0[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			iVec1[1] = iVec1[0];
			fRec3[1] = fRec3[0];
			fRec61[1] = fRec61[0];
			fRec64[1] = fRec64[0];
			fRec63[1] = fRec63[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec69[1] = fRec69[0];
			fRec71[1] = fRec71[0];
			fRec68[2] = fRec68[1];
			fRec68[1] = fRec68[0];
			fRec72[2] = fRec72[1];
			fRec72[1] = fRec72[0];
			fRec73[2] = fRec73[1];
			fRec73[1] = fRec73[0];
			fRec74[2] = fRec74[1];
			fRec74[1] = fRec74[0];
			fRec75[2] = fRec75[1];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec80[1] = fRec80[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec85[1] = fRec85[0];
			fRec84[1] = fRec84[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec86[1] = fRec86[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec91[1] = fRec91[0];
			fRec90[1] = fRec90[0];
			fRec95[1] = fRec95[0];
			fRec94[1] = fRec94[0];
			fRec81[2] = fRec81[1];
			fRec81[1] = fRec81[0];
			fRec79[2] = fRec79[1];
			fRec79[1] = fRec79[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec102[1] = fRec102[0];
			fRec106[1] = fRec106[0];
			fRec108[1] = fRec108[0];
			fRec107[1] = fRec107[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec105[1] = fRec105[0];
			fRec104[1] = fRec104[0];
			fRec115[1] = fRec115[0];
			fRec114[1] = fRec114[0];
			fRec113[1] = fRec113[0];
			fRec117[1] = fRec117[0];
			fRec116[1] = fRec116[0];
			fRec119[1] = fRec119[0];
			fRec120[1] = fRec120[0];
			fRec118[1] = fRec118[0];
			fRec127[1] = fRec127[0];
			fRec128[1] = fRec128[0];
			iRec129[1] = iRec129[0];
			fRec126[1] = fRec126[0];
			fRec125[1] = fRec125[0];
			fRec124[1] = fRec124[0];
			fRec123[1] = fRec123[0];
			fRec122[1] = fRec122[0];
			fRec121[1] = fRec121[0];
			fRec103[2] = fRec103[1];
			fRec103[1] = fRec103[0];
			fRec101[2] = fRec101[1];
			fRec101[1] = fRec101[0];
			fRec130[1] = fRec130[0];
			fRec131[1] = fRec131[0];
			fVec3[1] = fVec3[0];
			fRec132[1] = fRec132[0];
			fRec133[1] = fRec133[0];
			fRec134[1] = fRec134[0];
			fRec136[1] = fRec136[0];
			fRec139[1] = fRec139[0];
			fRec140[1] = fRec140[0];
			fRec141[1] = fRec141[0];
			fRec143[1] = fRec143[0];
			fRec142[1] = fRec142[0];
			fRec144[1] = fRec144[0];
			fRec146[1] = fRec146[0];
			fRec147[1] = fRec147[0];
			fRec149[1] = fRec149[0];
			fRec148[1] = fRec148[0];
			fRec150[1] = fRec150[0];
			fRec151[1] = fRec151[0];
			fRec145[1] = fRec145[0];
			iRec152[1] = iRec152[0];
			fRec153[1] = fRec153[0];
			fRec138[1] = fRec138[0];
			fRec155[1] = fRec155[0];
			fRec154[1] = fRec154[0];
			fRec137[2] = fRec137[1];
			fRec137[1] = fRec137[0];
			fRec135[2] = fRec135[1];
			fRec135[1] = fRec135[0];
			fRec156[1] = fRec156[0];
			fRec157[1] = fRec157[0];
			fRec158[1] = fRec158[0];
			fRec159[1] = fRec159[0];
			fRec160[1] = fRec160[0];
			fRec162[1] = fRec162[0];
			fRec163[1] = fRec163[0];
			fRec164[1] = fRec164[0];
			fRec166[2] = fRec166[1];
			fRec166[1] = fRec166[0];
			fRec165[2] = fRec165[1];
			fRec165[1] = fRec165[0];
			fRec161[2] = fRec161[1];
			fRec161[1] = fRec161[0];
			fRec167[1] = fRec167[0];
			fRec168[1] = fRec168[0];
			fRec170[1] = fRec170[0];
			fRec171[1] = fRec171[0];
			fRec169[1] = fRec169[0];
			fRec172[1] = fRec172[0];
			fRec173[1] = fRec173[0];
			fRec175[1] = fRec175[0];
			fRec176[1] = fRec176[0];
			fRec178[1] = fRec178[0];
			fRec180[1] = fRec180[0];
			fRec181[1] = fRec181[0];
			fRec182[1] = fRec182[0];
			fRec183[2] = fRec183[1];
			fRec183[1] = fRec183[0];
			fRec179[2] = fRec179[1];
			fRec179[1] = fRec179[0];
			fRec184[1] = fRec184[0];
			fRec185[1] = fRec185[0];
			fRec186[1] = fRec186[0];
			fRec187[1] = fRec187[0];
			fRec188[1] = fRec188[0];
			fRec189[1] = fRec189[0];
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fRec177[j0] = fRec177[j0 - 1];
			}
			for (int j1 = 4; j1 > 0; j1 = j1 - 1) {
				fRec190[j1] = fRec190[j1 - 1];
			}
			fRec191[1] = fRec191[0];
			fRec193[1] = fRec193[0];
			fRec194[1] = fRec194[0];
			fRec192[1] = fRec192[0];
			fRec174[2] = fRec174[1];
			fRec174[1] = fRec174[0];
			fRec195[1] = fRec195[0];
			fRec196[1] = fRec196[0];
			fRec197[1] = fRec197[0];
			fRec198[1] = fRec198[0];
			fRec199[1] = fRec199[0];
			fRec201[1] = fRec201[0];
			fRec203[1] = fRec203[0];
			fRec204[1] = fRec204[0];
			fRec207[1] = fRec207[0];
			fRec206[2] = fRec206[1];
			fRec206[1] = fRec206[0];
			fRec205[2] = fRec205[1];
			fRec205[1] = fRec205[0];
			fRec208[1] = fRec208[0];
			fRec211[1] = fRec211[0];
			fRec212[1] = fRec212[0];
			fRec213[1] = fRec213[0];
			fRec210[1] = fRec210[0];
			fRec209[1] = fRec209[0];
			fRec214[1] = fRec214[0];
			fRec216[1] = fRec216[0];
			fRec215[1] = fRec215[0];
			fRec220[1] = fRec220[0];
			fRec219[1] = fRec219[0];
			fRec221[1] = fRec221[0];
			fRec218[1] = fRec218[0];
			fRec217[1] = fRec217[0];
			fRec223[1] = fRec223[0];
			fRec222[1] = fRec222[0];
			fRec224[1] = fRec224[0];
			fRec202[2] = fRec202[1];
			fRec202[1] = fRec202[0];
			fVec4[1] = fVec4[0];
			fRec200[1] = fRec200[0];
			fRec225[1] = fRec225[0];
			fRec226[1] = fRec226[0];
			fRec60[1] = fRec60[0];
			fRec59[1] = fRec59[0];
			fVec5[1] = fVec5[0];
			fRec58[1] = fRec58[0];
			fRec57[2] = fRec57[1];
			fRec57[1] = fRec57[0];
			fRec56[2] = fRec56[1];
			fRec56[1] = fRec56[0];
			fRec55[2] = fRec55[1];
			fRec55[1] = fRec55[0];
			fRec54[2] = fRec54[1];
			fRec54[1] = fRec54[0];
			fRec53[2] = fRec53[1];
			fRec53[1] = fRec53[0];
			fRec52[2] = fRec52[1];
			fRec52[1] = fRec52[0];
			fRec51[2] = fRec51[1];
			fRec51[1] = fRec51[0];
			fRec50[2] = fRec50[1];
			fRec50[1] = fRec50[0];
			fRec49[2] = fRec49[1];
			fRec49[1] = fRec49[0];
			fRec48[2] = fRec48[1];
			fRec48[1] = fRec48[0];
			fRec47[2] = fRec47[1];
			fRec47[1] = fRec47[0];
			fRec46[2] = fRec46[1];
			fRec46[1] = fRec46[0];
			fRec45[2] = fRec45[1];
			fRec45[1] = fRec45[0];
			fRec44[2] = fRec44[1];
			fRec44[1] = fRec44[0];
			fRec43[2] = fRec43[1];
			fRec43[1] = fRec43[0];
			fRec42[2] = fRec42[1];
			fRec42[1] = fRec42[0];
			fRec41[2] = fRec41[1];
			fRec41[1] = fRec41[0];
			fRec40[2] = fRec40[1];
			fRec40[1] = fRec40[0];
			fRec39[2] = fRec39[1];
			fRec39[1] = fRec39[0];
			fRec38[2] = fRec38[1];
			fRec38[1] = fRec38[0];
			fRec37[2] = fRec37[1];
			fRec37[1] = fRec37[0];
			fRec36[2] = fRec36[1];
			fRec36[1] = fRec36[0];
			fRec35[2] = fRec35[1];
			fRec35[1] = fRec35[0];
			fRec34[2] = fRec34[1];
			fRec34[1] = fRec34[0];
			fRec33[2] = fRec33[1];
			fRec33[1] = fRec33[0];
			fRec32[2] = fRec32[1];
			fRec32[1] = fRec32[0];
			fRec31[2] = fRec31[1];
			fRec31[1] = fRec31[0];
			fRec30[2] = fRec30[1];
			fRec30[1] = fRec30[0];
			fRec29[2] = fRec29[1];
			fRec29[1] = fRec29[0];
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec27[2] = fRec27[1];
			fRec27[1] = fRec27[0];
			fRec26[2] = fRec26[1];
			fRec26[1] = fRec26[0];
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec24[2] = fRec24[1];
			fRec24[1] = fRec24[0];
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec227[1] = fRec227[0];
			fRec231[2] = fRec231[1];
			fRec231[1] = fRec231[0];
			fRec230[2] = fRec230[1];
			fRec230[1] = fRec230[0];
			fRec229[2] = fRec229[1];
			fRec229[1] = fRec229[0];
			fRec228[1] = fRec228[0];
			fRec235[2] = fRec235[1];
			fRec235[1] = fRec235[0];
			fRec234[2] = fRec234[1];
			fRec234[1] = fRec234[0];
			fRec233[2] = fRec233[1];
			fRec233[1] = fRec233[0];
			fRec232[1] = fRec232[0];
			fRec239[2] = fRec239[1];
			fRec239[1] = fRec239[0];
			fRec238[2] = fRec238[1];
			fRec238[1] = fRec238[0];
			fRec237[2] = fRec237[1];
			fRec237[1] = fRec237[0];
			fRec236[1] = fRec236[0];
			fRec243[2] = fRec243[1];
			fRec243[1] = fRec243[0];
			fRec242[2] = fRec242[1];
			fRec242[1] = fRec242[0];
			fRec241[2] = fRec241[1];
			fRec241[1] = fRec241[0];
			fRec240[1] = fRec240[0];
			fRec247[2] = fRec247[1];
			fRec247[1] = fRec247[0];
			fRec246[2] = fRec246[1];
			fRec246[1] = fRec246[0];
			fRec245[2] = fRec245[1];
			fRec245[1] = fRec245[0];
			fRec244[1] = fRec244[0];
			fRec251[2] = fRec251[1];
			fRec251[1] = fRec251[0];
			fRec250[2] = fRec250[1];
			fRec250[1] = fRec250[0];
			fRec249[2] = fRec249[1];
			fRec249[1] = fRec249[0];
			fRec248[1] = fRec248[0];
			fRec255[2] = fRec255[1];
			fRec255[1] = fRec255[0];
			fRec254[2] = fRec254[1];
			fRec254[1] = fRec254[0];
			fRec253[2] = fRec253[1];
			fRec253[1] = fRec253[0];
			fRec252[1] = fRec252[0];
			fRec259[2] = fRec259[1];
			fRec259[1] = fRec259[0];
			fRec258[2] = fRec258[1];
			fRec258[1] = fRec258[0];
			fRec257[2] = fRec257[1];
			fRec257[1] = fRec257[0];
			fRec256[1] = fRec256[0];
			fRec263[2] = fRec263[1];
			fRec263[1] = fRec263[0];
			fRec262[2] = fRec262[1];
			fRec262[1] = fRec262[0];
			fRec261[2] = fRec261[1];
			fRec261[1] = fRec261[0];
			fRec260[1] = fRec260[0];
			fRec267[2] = fRec267[1];
			fRec267[1] = fRec267[0];
			fRec266[2] = fRec266[1];
			fRec266[1] = fRec266[0];
			fRec265[2] = fRec265[1];
			fRec265[1] = fRec265[0];
			fRec264[1] = fRec264[0];
			fRec271[2] = fRec271[1];
			fRec271[1] = fRec271[0];
			fRec270[2] = fRec270[1];
			fRec270[1] = fRec270[0];
			fRec269[2] = fRec269[1];
			fRec269[1] = fRec269[0];
			fRec268[1] = fRec268[0];
			fRec275[2] = fRec275[1];
			fRec275[1] = fRec275[0];
			fRec274[2] = fRec274[1];
			fRec274[1] = fRec274[0];
			fRec273[2] = fRec273[1];
			fRec273[1] = fRec273[0];
			fRec272[1] = fRec272[0];
			fRec279[2] = fRec279[1];
			fRec279[1] = fRec279[0];
			fRec278[2] = fRec278[1];
			fRec278[1] = fRec278[0];
			fRec277[2] = fRec277[1];
			fRec277[1] = fRec277[0];
			fRec276[1] = fRec276[0];
			fRec283[2] = fRec283[1];
			fRec283[1] = fRec283[0];
			fRec282[2] = fRec282[1];
			fRec282[1] = fRec282[0];
			fRec281[2] = fRec281[1];
			fRec281[1] = fRec281[0];
			fRec280[1] = fRec280[0];
			fRec287[2] = fRec287[1];
			fRec287[1] = fRec287[0];
			fRec286[2] = fRec286[1];
			fRec286[1] = fRec286[0];
			fRec285[2] = fRec285[1];
			fRec285[1] = fRec285[0];
			fRec284[1] = fRec284[0];
			fRec291[2] = fRec291[1];
			fRec291[1] = fRec291[0];
			fRec290[2] = fRec290[1];
			fRec290[1] = fRec290[0];
			fRec289[2] = fRec289[1];
			fRec289[1] = fRec289[0];
			fRec288[1] = fRec288[0];
			fRec295[2] = fRec295[1];
			fRec295[1] = fRec295[0];
			fRec294[2] = fRec294[1];
			fRec294[1] = fRec294[0];
			fRec293[2] = fRec293[1];
			fRec293[1] = fRec293[0];
			fRec292[1] = fRec292[0];
			fRec299[2] = fRec299[1];
			fRec299[1] = fRec299[0];
			fRec298[2] = fRec298[1];
			fRec298[1] = fRec298[0];
			fRec297[2] = fRec297[1];
			fRec297[1] = fRec297[0];
			fRec296[1] = fRec296[0];
			fRec300[1] = fRec300[0];
		}
	}

};

/***************************END USER SECTION ***************************/

/*******************BEGIN ARCHITECTURE SECTION (part 2/2)***************/

int main(int argc, char* argv[])
{
    if (isopt(argv, "-h") || isopt(argv, "-help")) {
        cout << argv[0] << " [-control] [-run <num>] [-bs <frames>]" << endl;
        return 0;
    }

    bool is_control = isopt(argv, "-control");
    int run = lopt(argv, "-run", 1);
    int buffer_size = lopt(argv, "-bs", 512);
    
    bench<FAUSTFLOAT>(new mydsp(), argv[0], run, buffer_size, is_control);
}

/******************** END bench.cpp ****************/

#endif
