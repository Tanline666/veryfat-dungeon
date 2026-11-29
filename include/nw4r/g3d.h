#ifndef NW4R_PUBLIC_G3D_H
#define NW4R_PUBLIC_G3D_H

#include <nw4r/g3d/3dsmax.h>
#include <nw4r/g3d/anmchr.h>
#include <nw4r/g3d/anmclr.h>
#include <nw4r/g3d/anmobj.h>
#include <nw4r/g3d/anmscn.h>
#include <nw4r/g3d/anmshp.h>
#include <nw4r/g3d/anmtexpat.h>
#include <nw4r/g3d/anmtexsrt.h>
#include <nw4r/g3d/anmvis.h>
#include <nw4r/g3d/basic.h>
#include <nw4r/g3d/calcmaterial.h>
#include <nw4r/g3d/calcview.h>
#include <nw4r/g3d/calcvtx.h>
#include <nw4r/g3d/calcworld.h>
#include <nw4r/g3d/camera.h>
#include <nw4r/g3d/dcc.h>
#include <nw4r/g3d/draw.h>
#include <nw4r/g3d/draw1mat1shp.h>
#include <nw4r/g3d/fog.h>
#include <nw4r/g3d/init.h>
#include <nw4r/g3d/light.h>
#include <nw4r/g3d/maya.h>
#include <nw4r/g3d/obj.h>
#include <nw4r/g3d/rtti.h>
#include <nw4r/g3d/scngroupex.h>
#include <nw4r/g3d/scnmdl.h>
#include <nw4r/g3d/scnmdl1mat1shp.h>
#include <nw4r/g3d/scnmdlsmpl.h>
#include <nw4r/g3d/scnobj.h>
#include <nw4r/g3d/scnproc.h>
#include <nw4r/g3d/scnrfl.h>
#include <nw4r/g3d/scnroot.h>
#include <nw4r/g3d/state.h>
#include <nw4r/g3d/transform.h>
#include <nw4r/g3d/workmem.h>
#include <nw4r/g3d/xsi.h>

/******************************************************************************
 *
 * Resources
 *
 ******************************************************************************/

#include <nw4r/g3d/res/resanm.h>
#include <nw4r/g3d/res/resanmamblight.h>
#include <nw4r/g3d/res/resanmcamera.h>
#include <nw4r/g3d/res/resanmchr.h>
#include <nw4r/g3d/res/resanmclr.h>
#include <nw4r/g3d/res/resanmfog.h>
#include <nw4r/g3d/res/resanmlight.h>
#include <nw4r/g3d/res/resanmscn.h>
#include <nw4r/g3d/res/resanmshp.h>
#include <nw4r/g3d/res/resanmtexpat.h>
#include <nw4r/g3d/res/resanmtexsrt.h>
#include <nw4r/g3d/res/resanmvis.h>
#include <nw4r/g3d/res/rescommon.h>
#include <nw4r/g3d/res/resdict.h>
#include <nw4r/g3d/res/resfile.h>
#include <nw4r/g3d/res/reslightset.h>
#include <nw4r/g3d/res/resmat.h>
#include <nw4r/g3d/res/resmdl.h>
#include <nw4r/g3d/res/resnode.h>
#include <nw4r/g3d/res/respltt.h>
#include <nw4r/g3d/res/resshp.h>
#include <nw4r/g3d/res/restev.h>
#include <nw4r/g3d/res/restex.h>
#include <nw4r/g3d/res/resvtx.h>

/******************************************************************************
 *
 * Platform-specific
 *
 ******************************************************************************/

#include <nw4r/g3d/platform/allocator.h>
#include <nw4r/g3d/platform/cpu.h>
#include <nw4r/g3d/platform/gpu.h>
#include <nw4r/g3d/platform/tmem.h>

#endif
