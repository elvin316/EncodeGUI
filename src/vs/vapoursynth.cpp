/****************************************************************************
 * Copyright (C) 2022 DaGoose
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 ****************************************************************************/

#include <QtCore/QDir>
#include <QtCore/QCoreApplication>
#include "vapoursynth.hpp"

/// <summary>
/// Sets the VapourSynth plugins to use.
/// </summary>
QString VapourSynth::plugin(QString path) {
	QString escaped = path;
	escaped.replace(QString("\\"), QString("\\\\")).replace(QString("\""), QString("\\\""));
	return(QString("core.std.LoadPlugin(\"%1\")\n").arg(escaped));
}

/// <summary>
/// Includes required python nodes.
/// </summary>
QString VapourSynth::include(int threads, int cacheSize) {
	#ifdef Q_OS_WINDOWS
	QString vsDir = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QString("\\vs"));
	QString siteDir = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QString("\\vs\\Lib\\site-packages"));
	QString vsRifeDir = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QString("\\vs\\vsrife"));
	return(QString(
		"# This file was generated using EncodeGUI\n\n"
		"import sys, os, tempfile, logging\n"
		"sys.stdout = sys.stderr\n"
		"try:\n"
		"    _old_stdout_fd = os.dup(1)\n"
		"    os.dup2(2, 1)\n"
		"except Exception:\n"
		"    _old_stdout_fd = None\n"
		"try:\n"
		"    import ctypes\n"
		"    ctypes.windll.kernel32.SetErrorMode(0x8001)\n"
		"except Exception:\n"
		"    pass\n"
		"try:\n"
		"    import site\n"
		"    site.main()\n"
		"except Exception:\n"
		"    pass\n"
		"_eg_dll_cookies = []\n"
		"for _p in [r'%1', os.path.join(r'%1', 'DLLs'), os.path.join(r'%1', 'Library', 'bin'), r'%3', r'%2']:\n"
		"    if _p in [r'%1', r'%3', r'%2'] and os.path.exists(_p):\n"
		"        while _p in sys.path:\n"
		"            sys.path.remove(_p)\n"
		"        sys.path.insert(0, _p)\n"
		"    if os.path.isdir(_p):\n"
		"        os.environ['PATH'] = _p + os.pathsep + os.environ.get('PATH', '')\n"
		"        if hasattr(os, 'add_dll_directory'):\n"
		"            try:\n"
		"                _eg_dll_cookies.append(os.add_dll_directory(_p))\n"
		"            except Exception:\n"
		"                pass\n"
		"        if _p in [r'%1', r'%3', r'%2']:\n"
		"            for _sub in ['torch/lib', 'torch_tensorrt/lib', 'tensorrt_libs', 'tensorrt', 'tensorrt_cu12_libs', 'tensorrt_cu13_libs']:\n"
		"                _sub_d = os.path.join(_p, os.path.normpath(_sub))\n"
		"                if os.path.isdir(_sub_d):\n"
		"                    os.environ['PATH'] = _sub_d + os.pathsep + os.environ.get('PATH', '')\n"
		"                    if hasattr(os, 'add_dll_directory'):\n"
		"                        try:\n"
		"                            _eg_dll_cookies.append(os.add_dll_directory(_sub_d))\n"
		"                        except Exception:\n"
		"                            pass\n"
		"if 'torch' in sys.modules and not hasattr(sys.modules['torch'], 'nn'):\n"
		"    del sys.modules['torch']\n\n"
		"_trt_dir = os.path.join(os.getenv('LOCALAPPDATA', tempfile.gettempdir()), 'EncodeGUI', 'trt_cache')\n"
		"try:\n"
		"    os.makedirs(_trt_dir, exist_ok=True)\n"
		"    import vsrife, shutil\n"
		"    _v_md = getattr(vsrife, 'model_dir', None)\n"
		"    if _v_md and os.path.isdir(_v_md) and os.path.isdir(_trt_dir):\n"
		"        for _f in os.listdir(_v_md):\n"
		"            if (_f.endswith('.ts') or _f.endswith('.encode') or _f.endswith('.engine')) and not os.path.exists(os.path.join(_trt_dir, _f)):\n"
		"                try:\n"
		"                    shutil.copy2(os.path.join(_v_md, _f), os.path.join(_trt_dir, _f))\n"
		"                except Exception:\n"
		"                    pass\n"
		"        for _f in os.listdir(_trt_dir):\n"
		"            if (_f.endswith('.ts') or _f.endswith('.encode') or _f.endswith('.engine')) and not os.path.exists(os.path.join(_v_md, _f)):\n"
		"                try:\n"
		"                    shutil.copy2(os.path.join(_trt_dir, _f), os.path.join(_v_md, _f))\n"
		"                except Exception:\n"
		"                    pass\n"
		"except Exception:\n"
		"    pass\n\n"
		"try:\n"
		"    import tensorrt\n"
		"    if not hasattr(tensorrt, '__version__'):\n"
		"        _tv = getattr(tensorrt, 'version', None)\n"
		"        if not _tv:\n"
		"            try:\n"
		"                import importlib.metadata\n"
		"                _tv = importlib.metadata.version('tensorrt')\n"
		"            except Exception:\n"
		"                _tv = '10.0.0'\n"
		"        tensorrt.__version__ = str(_tv)\n"
		"except Exception:\n"
		"    pass\n\n"
		"try:\n"
		"    import torch_tensorrt\n"
		"    if not hasattr(torch_tensorrt, '__version__'):\n"
		"        torch_tensorrt.__version__ = '2.0.0'\n"
		"    if hasattr(torch_tensorrt, 'logging') and hasattr(torch_tensorrt.logging, 'set_reportable_log_level'):\n"
		"        torch_tensorrt.logging.set_reportable_log_level(torch_tensorrt.logging.Level.Error)\n"
		"    logging.getLogger('torch_tensorrt').setLevel(logging.ERROR)\n"
		"except Exception:\n"
		"    pass\n\n"
		"try:\n"
		"    import torch\n"
		"    if hasattr(torch, 'load'):\n"
		"        _orig_torch_load = torch.load\n"
		"        def _safe_torch_load(*args, **kwargs):\n"
		"            kwargs.pop('mmap', None)\n"
		"            return _orig_torch_load(*args, **kwargs)\n"
		"        torch.load = _safe_torch_load\n"
		"    if hasattr(torch.nn.Module, 'load_state_dict'):\n"
		"        _orig_load_state_dict = torch.nn.Module.load_state_dict\n"
		"        def _safe_load_state_dict(self, state_dict, strict=True, assign=False):\n"
		"            try:\n"
		"                return _orig_load_state_dict(self, state_dict, strict=strict, assign=assign)\n"
		"            except TypeError:\n"
		"                return _orig_load_state_dict(self, state_dict, strict=strict)\n"
		"        torch.nn.Module.load_state_dict = _safe_load_state_dict\n"
		"    if not hasattr(torch, 'set_float32_matmul_precision'):\n"
		"        torch.set_float32_matmul_precision = lambda *a, **k: None\n"
		"except Exception:\n"
		"    pass\n\n"
		"try:\n"
		"    from tqdm import tqdm\n"
		"except Exception:\n"
		"    import types\n"
		"    _t_mod = types.ModuleType('tqdm')\n"
		"    class _Tqdm:\n"
		"        def __init__(self, *a, **k): pass\n"
		"        def __enter__(self): return self\n"
		"        def __exit__(self, *a): pass\n"
		"        def update(self, *a): pass\n"
		"    _t_mod.tqdm = _Tqdm\n"
		"    sys.modules['tqdm'] = _t_mod\n\n"
		"try:\n"
		"    import requests\n"
		"except Exception:\n"
		"    import types, urllib.request\n"
		"    class _ReqResponse:\n"
		"        def __init__(self, resp):\n"
		"            self._resp = resp\n"
		"            self.headers = resp.headers\n"
		"        def iter_content(self, chunk_size=4096):\n"
		"            while True:\n"
		"                chunk = self._resp.read(chunk_size)\n"
		"                if not chunk:\n"
		"                    break\n"
		"                yield chunk\n"
		"    class _RequestsMod(types.ModuleType):\n"
		"        @staticmethod\n"
		"        def get(url, stream=False):\n"
		"            req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})\n"
		"            return _ReqResponse(urllib.request.urlopen(req))\n"
		"    sys.modules['requests'] = _RequestsMod('requests')\n\n"
		"def _eg_download_file(_url, _dest):\n"
		"    import shutil, subprocess\n"
		"    if not _url.startswith(('http://', 'https://')):\n"
		"        _url = 'https://github.com/HolyWu/vs-rife/releases/download/model/' + _url.lstrip('/')\n"
		"    _parent = os.path.dirname(_dest)\n"
		"    if _parent:\n"
		"        os.makedirs(_parent, exist_ok=True)\n"
		"    _tmp = _dest + f'.part.{os.getpid()}'\n"
		"    def _cleanup_tmp():\n"
		"        try:\n"
		"            if os.path.exists(_tmp):\n"
		"                os.remove(_tmp)\n"
		"        except Exception:\n"
		"            pass\n"
		"    def _finish_dl():\n"
		"        if os.path.exists(_tmp) and os.path.getsize(_tmp) > 100000:\n"
		"            os.replace(_tmp, _dest)\n"
		"            return True\n"
		"        _cleanup_tmp()\n"
		"        return False\n"
		"    try:\n"
		"        import ssl, urllib.request\n"
		"        _req = urllib.request.Request(_url, headers={'User-Agent': 'Mozilla/5.0'})\n"
		"        with urllib.request.urlopen(_req, timeout=120) as _resp:\n"
		"            if getattr(_resp, 'status', 200) == 200:\n"
		"                with open(_tmp, 'wb') as _out:\n"
		"                    while True:\n"
		"                        _chunk = _resp.read(65536)\n"
		"                        if not _chunk:\n"
		"                            break\n"
		"                        _out.write(_chunk)\n"
		"        if _finish_dl():\n"
		"            return True\n"
		"    except Exception:\n"
		"        _cleanup_tmp()\n"
		"    try:\n"
		"        _sys_curl = os.path.join(os.getenv('SystemRoot', 'C:/Windows'), 'System32', 'curl.exe')\n"
		"        _curl = _sys_curl if os.path.isfile(_sys_curl) else (shutil.which('curl.exe') or shutil.which('curl'))\n"
		"        if _curl:\n"
		"            subprocess.run([_curl, '-f', '-s', '-S', '-L', '--retry', '3', '--connect-timeout', '20', '-o', _tmp, _url], check=True, stdout=subprocess.DEVNULL, stderr=sys.stderr, timeout=600)\n"
		"            if _finish_dl():\n"
		"                return True\n"
		"    except Exception:\n"
		"        _cleanup_tmp()\n"
		"    try:\n"
		"        _env = os.environ.copy()\n"
		"        _env['EG_DL_URL'] = _url\n"
		"        _env['EG_DL_OUT'] = _tmp\n"
		"        subprocess.run(['powershell.exe', '-NoProfile', '-NonInteractive', '-Command', \"[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; $ProgressPreference = 'SilentlyContinue'; Invoke-WebRequest -UseBasicParsing -Uri $env:EG_DL_URL -OutFile $env:EG_DL_OUT\"], check=True, env=_env, stdout=subprocess.DEVNULL, stderr=sys.stderr, timeout=600)\n"
		"        if _finish_dl():\n"
		"            return True\n"
		"    except Exception:\n"
		"        _cleanup_tmp()\n"
		"    return False\n\n"
		"try:\n"
		"    import shutil\n"
		"    import vsrife as _vsrife_mod\n"
		"    from vsrife import rife as _vs_rife_raw\n"
		"    _ORIG_VSRIFE_MODEL_DIR = getattr(_vsrife_mod, 'model_dir', None)\n"
		"    def _eg_vsrife_dl(_u):\n"
		"        _dst_dir = getattr(_vsrife_mod, 'model_dir', None) or _ORIG_VSRIFE_MODEL_DIR or os.path.join(r'%1', 'vsrife', 'models')\n"
		"        _dest = os.path.join(_dst_dir, _u.split('/')[-1])\n"
		"        if not _eg_download_file(_u, _dest):\n"
		"            raise RuntimeError(f'Failed to download RIFE model {_u}')\n"
		"    if hasattr(_vsrife_mod, 'download_model'):\n"
		"        _vsrife_mod.download_model = _eg_vsrife_dl\n"
		"    _vsrife_main = sys.modules.get('vsrife.__main__')\n"
		"    if _vsrife_main is not None and hasattr(_vsrife_main, 'download_model'):\n"
		"        _vsrife_main.download_model = _eg_vsrife_dl\n"
		"    def RIFE(*args, **kwargs):\n"
		"        _req_trt = kwargs.get('trt', False)\n"
		"        if _req_trt and (not hasattr(torch, 'export') or not hasattr(torch.export, 'export')):\n"
		"            kwargs['trt'] = False\n"
		"            kwargs.pop('trt_cache_dir', None)\n"
		"        elif _req_trt:\n"
		"            kwargs['trt_static_shape'] = True\n"
		"        if kwargs.get('fps_num') and kwargs.get('fps_den'):\n"
		"            from fractions import Fraction\n"
		"            _f_num = kwargs.pop('fps_num')\n"
		"            _f_den = kwargs.pop('fps_den')\n"
		"            if len(args) > 0 and hasattr(args[0], 'fps') and args[0].fps > 0:\n"
		"                _factor = (Fraction(_f_num, _f_den) / args[0].fps).limit_denominator(100)\n"
		"                if _factor <= 1:\n"
		"                    _factor = Fraction(2, 1)\n"
		"            else:\n"
		"                _factor = Fraction(2, 1)\n"
		"            kwargs['factor_num'] = _factor.numerator\n"
		"            kwargs['factor_den'] = _factor.denominator\n"
		"        _m = kwargs.get('model', '4.26')\n"
		"        _fname = f'flownet_v{_m}.pkl'\n"
		"        _user_models = os.path.join(os.getenv('LOCALAPPDATA', tempfile.gettempdir()), 'EncodeGUI', 'rife_models')\n"
		"        _cand_dirs = []\n"
		"        _seen_dirs = set()\n"
		"        for _d in [_ORIG_VSRIFE_MODEL_DIR, _user_models, os.path.join(r'%1', 'vsrife', 'models'), os.path.join(r'%1', 'Lib', 'site-packages', 'vsrife', 'models'), os.path.join(r'%1', 'models')]:\n"
		"            if _d:\n"
		"                _nd = os.path.normcase(os.path.abspath(_d))\n"
		"                if _nd not in _seen_dirs:\n"
		"                    _seen_dirs.add(_nd)\n"
		"                    _cand_dirs.append(_d)\n"
		"        _found_path = None\n"
		"        for _d in _cand_dirs:\n"
		"            _cand = os.path.join(_d, _fname)\n"
		"            if os.path.isfile(_cand) and os.path.getsize(_cand) > 100000:\n"
		"                _found_path = _cand\n"
		"                break\n"
		"        if _found_path:\n"
		"            _found_dir = os.path.dirname(_found_path)\n"
		"            if _ORIG_VSRIFE_MODEL_DIR and os.path.normcase(os.path.abspath(_found_dir)) != os.path.normcase(os.path.abspath(_ORIG_VSRIFE_MODEL_DIR)):\n"
		"                _orig_dest = os.path.join(_ORIG_VSRIFE_MODEL_DIR, _fname)\n"
		"                _copy_tmp = _orig_dest + f'.part.{os.getpid()}'\n"
		"                try:\n"
		"                    os.makedirs(_ORIG_VSRIFE_MODEL_DIR, exist_ok=True)\n"
		"                    shutil.copyfile(_found_path, _copy_tmp)\n"
		"                    os.replace(_copy_tmp, _orig_dest)\n"
		"                    _vsrife_mod.model_dir = _ORIG_VSRIFE_MODEL_DIR\n"
		"                except Exception:\n"
		"                    try:\n"
		"                        if os.path.exists(_copy_tmp):\n"
		"                            os.remove(_copy_tmp)\n"
		"                    except Exception:\n"
		"                        pass\n"
		"                    _vsrife_mod.model_dir = _found_dir\n"
		"            else:\n"
		"                _vsrife_mod.model_dir = _found_dir\n"
		"        elif kwargs.get('auto_download', True):\n"
		"            _dest_dir = _user_models\n"
		"            if _ORIG_VSRIFE_MODEL_DIR:\n"
		"                try:\n"
		"                    os.makedirs(_ORIG_VSRIFE_MODEL_DIR, exist_ok=True)\n"
		"                    _probe = os.path.join(_ORIG_VSRIFE_MODEL_DIR, f'.eg_probe_{os.getpid()}')\n"
		"                    with open(_probe, 'wb') as _pf:\n"
		"                        _pf.write(b'1')\n"
		"                    os.remove(_probe)\n"
		"                    _dest_dir = _ORIG_VSRIFE_MODEL_DIR\n"
		"                except Exception:\n"
		"                    _dest_dir = _user_models\n"
		"            _url = f'https://github.com/HolyWu/vs-rife/releases/download/model/{_fname}'\n"
		"            if _eg_download_file(_url, os.path.join(_dest_dir, _fname)):\n"
		"                _vsrife_mod.model_dir = _dest_dir\n"
		"            else:\n"
		"                import vapoursynth as _vs_mod\n"
		"                raise _vs_mod.Error(f'rife: failed to download {_fname} from {_url}. Download it manually and place it in {_user_models}')\n"
		"        elif _ORIG_VSRIFE_MODEL_DIR:\n"
		"            _vsrife_mod.model_dir = _ORIG_VSRIFE_MODEL_DIR\n"
		"        try:\n"
		"            return _vs_rife_raw(*args, **kwargs)\n"
		"        except Exception as _err:\n"
		"            try:\n"
		"                import vapoursynth as _vs_mod\n"
		"            except Exception:\n"
		"                _vs_mod = None\n"
		"            if _req_trt and kwargs.get('trt', False) and not (_vs_mod is not None and isinstance(_err, _vs_mod.Error)):\n"
		"                kwargs['trt'] = False\n"
		"                kwargs.pop('trt_static_shape', None)\n"
		"                kwargs.pop('trt_cache_dir', None)\n"
		"                return _vs_rife_raw(*args, **kwargs)\n"
		"            raise _err\n"
		"except ImportError:\n"
		"    try:\n"
		"        from vsrife import RIFE\n"
		"    except ImportError as _e:\n"
		"        raise ImportError(f\"Could not load RIFE module. Ensure 'vsrife' and 'torch' are installed in the EncodeGUI vs environment: {_e}\")\n\n"
		"import muvsfunc as mf\n"
		"import vapoursynth as vs\n"
		"from vapoursynth import core\n"
		"try:\n"
		"    _num_threads = int(os.getenv(\"EG_VS_THREADS\", \"%4\"))\n"
		"    if _num_threads > 0:\n"
		"        core.num_threads = _num_threads\n"
		"    _cache_size = int(os.getenv(\"EG_VS_CACHE\", \"%5\"))\n"
		"    if _cache_size > 0:\n"
		"        core.max_cache_size = _cache_size\n"
		"except Exception:\n"
		"    pass\n\n"
	).arg(vsDir).arg(siteDir).arg(vsRifeDir).arg(threads).arg(cacheSize));
	#endif
	#ifdef Q_OS_DARWIN
	return(QString(
		"# This file was generated using EncodeGUI\n\n"
		"import os\n"
		"import muvsfunc as mf\n"
		"import vapoursynth as vs\n"
		"from vapoursynth import core\n\n"
		"try:\n"
		"    _num_threads = int(os.getenv(\"EG_VS_THREADS\", \"%1\"))\n"
		"    if _num_threads > 0:\n"
		"        core.num_threads = _num_threads\n"
		"    _cache_size = int(os.getenv(\"EG_VS_CACHE\", \"%2\"))\n"
		"    if _cache_size > 0:\n"
		"        core.max_cache_size = _cache_size\n"
		"except Exception:\n"
		"    pass\n\n"
	).arg(threads).arg(cacheSize));
	#endif
}

/// <summary>
/// Configures the source video for piping.
/// </summary>
/// <param name="path">The source video file path.</param>
/// <returns>String representation of the script.</returns>
QString VapourSynth::input(QString path, QString id) {
	QString escapedPath = path;
	escapedPath.replace(QString("\\"), QString("\\\\")).replace(QString("\""), QString("\\\""));
	QString escapedId = id;
	escapedId.replace(QString("\\"), QString("\\\\")).replace(QString("\""), QString("\\\""));
	#ifdef Q_OS_WINDOWS
	return(QString(
		"\ndef _eg_load_source(src, cache_path):\n"
		"    ext = os.path.splitext(src)[1].lower()\n"
		"    if ext in ['.mp4', '.mov', '.m4v', '.3gp', '.3g2', '.mj2']:\n"
		"        try:\n"
		"            c = core.lsmas.LibavSMASHSource(source=src)\n"
		"            if hasattr(c, 'num_frames') and c.num_frames > 1:\n"
		"                return c\n"
		"        except Exception:\n"
		"            pass\n"
		"    try:\n"
		"        c = core.lsmas.LWLibavSource(source=src, cachefile=cache_path)\n"
		"        if hasattr(c, 'num_frames') and c.num_frames > 1:\n"
		"            return c\n"
		"    except Exception:\n"
		"        pass\n"
		"    try:\n"
		"        if os.path.exists(cache_path):\n"
		"            os.remove(cache_path)\n"
		"    except Exception:\n"
		"        pass\n"
		"    try:\n"
		"        c = core.lsmas.LWLibavSource(source=src, cache=0, repeat_control=False)\n"
		"        if hasattr(c, 'num_frames') and c.num_frames > 1:\n"
		"            return c\n"
		"    except Exception:\n"
		"        pass\n"
		"    try:\n"
		"        c = core.lsmas.LibavSMASHSource(source=src)\n"
		"        if hasattr(c, 'num_frames') and c.num_frames > 1:\n"
		"            return c\n"
		"    except Exception:\n"
		"        pass\n"
		"    try:\n"
		"        import subprocess, shutil, atexit\n"
		"        _ff = shutil.which('ffmpeg')\n"
		"        if not _ff:\n"
		"            for _cand in [\n"
		"                os.path.join(os.getenv('PROGRAMFILES', 'C:/Program Files'), 'EncodeGUI', 'lib', 'ffmpeg.exe'),\n"
		"                'C:/Program Files/EncodeGUI/lib/ffmpeg.exe'\n"
		"            ]:\n"
		"                if os.path.exists(_cand):\n"
		"                    _ff = _cand\n"
		"                    break\n"
		"        if _ff:\n"
		"            _remux_mp4 = os.path.join(tempfile.gettempdir(), f'eg_remux_{os.getpid()}.mp4')\n"
		"            subprocess.run([_ff, '-y', '-hide_banner', '-v', 'error', '-i', src, '-c', 'copy', '-map', '0:v:0', '-movflags', '+faststart', _remux_mp4], check=True, timeout=300)\n"
		"            if os.path.exists(_remux_mp4):\n"
		"                atexit.register(lambda: os.remove(_remux_mp4) if os.path.exists(_remux_mp4) else None)\n"
		"                c = core.lsmas.LibavSMASHSource(source=_remux_mp4)\n"
		"                if hasattr(c, 'num_frames') and c.num_frames > 1:\n"
		"                    return c\n"
		"    except Exception:\n"
		"        pass\n"
		"    return core.lsmas.LWLibavSource(source=src, cachefile=cache_path)\n\n"
		"clip = _eg_load_source(\"%1\", os.path.join(tempfile.gettempdir(), \"%2.lwi\"))\n\n"
	).arg(escapedPath).arg(escapedId));
	#endif
	#ifdef Q_OS_DARWIN
	return(QString("\nclip = core.ffms2.Source(source=\"%1\", cachefile=os.getenv(\"HOME\") + \"/Library/Caches/TemporaryItems/%2.ffindex\")\n\n").arg(escapedPath).arg(escapedId));
	#endif
}

/// <summary>
/// Enabled scene change detection for frame interpolation.
/// </summary>
/// <param name="threshold">The sensitivity level for the scene change detection.</param>
/// <returns>String representation of the script.</returns>
QString VapourSynth::scDetect(QString threshold) {
	return(QString("clip = core.misc.SCDetect(clip, threshold=%1)\n").arg(threshold));
}

/// <summary>
/// Concludes the clip for output pipe.
/// </summary>
/// <returns>String representation of the script.</returns>
QString VapourSynth::concludeClip() {
#ifdef Q_OS_WINDOWS
	return(QString("try:\n    if '_old_stdout_fd' in globals() and _old_stdout_fd is not None:\n        os.dup2(_old_stdout_fd, 1)\n        os.close(_old_stdout_fd)\nexcept Exception:\n    pass\nclip.set_output()"));
#else
	return(QString("clip.set_output()"));
#endif
}

/// <summary>
/// Adds a new line to the script.
/// </summary>
/// <returns>String representation of the script.</returns>
QString VapourSynth::newLine() {
	return(QString("\n"));
}

/// <summary>
/// Anti-Aliasing (EIDAA)
/// </summary>
/// <returns>String representation of the script.</returns>
QString VapourSynth::antiA() {
	return(QString("clip = mf.ediaa(clip)\n\n"));
}