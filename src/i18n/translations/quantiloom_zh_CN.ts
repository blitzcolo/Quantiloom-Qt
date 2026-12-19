<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
<context>
    <name>AtmosphericPanel</name>
    <message>
        <source>Analytic sky</source>
        <translation>解析天空</translation>
    </message>
    <message>
        <source>Clear sky (Berdahl-Fromberg)</source>
        <translation type="vanished">晴空模型（Berdahl-Fromberg）</translation>
    </message>
    <message>
        <source>A partly transparent slab of air rather than one blackbody: the zenith reads far colder than the horizon, which is what a thermal camera sees and what drives radiative cooling. Off gives the isotropic sky, as warm overhead as at the horizon.</source>
        <translation type="vanished">把天空当作半透明气层而非单一黑体：天顶远比地平线冷，这正是热像仪所见，也是辐射冷却的成因。关闭则回到各向同性天空，头顶与地平线一样暖。</translation>
    </message>
    <message>
        <source>Air temperature:</source>
        <translation>气温：</translation>
    </message>
    <message>
        <source>Temperature of the air itself. With the clear sky on it is the sky&apos;s Planck temperature, which the emissivity then makes read colder; with it off it is the whole of the thermal sky.</source>
        <translation type="vanished">空气本身的温度。启用晴空模型时它是天空的普朗克温度，再由发射率使其读数更低；关闭时它就是热波段天空的全部。</translation>
    </message>
    <message>
        <source>Relative humidity:</source>
        <translation>相对湿度：</translation>
    </message>
    <message>
        <source>How much water vapour is in the way. It is the vapour that radiates: a humid sky reads warmer, and a dry one lets more of the cold background through.</source>
        <translation>视线上有多少水汽。辐射来自水汽：湿润的天空读数更暖，干燥的天空则让更多冷背景透过来。</translation>
    </message>
    <message>
        <source>These live in the lighting parameters. The network model below supersedes them entirely — it measures this sky rather than correlating it.</source>
        <translation type="vanished">这些值存放在光照参数中。下方的神经网络模型会完全取代它们——它测量这片天空，而非用经验关系拟合。</translation>
    </message>
    <message>
        <source>Isotropic: the sky is one blackbody at the air temperature.</source>
        <translation>各向同性：天空是气温下的单一黑体。</translation>
    </message>
    <message>
        <source>Dew point %1 °C, zenith emissivity %2, effective sky %3 K (%4 K below the air).</source>
        <translation>露点 %1 °C，天顶发射率 %2，有效天空温度 %3 K（比气温低 %4 K）。</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>The surface energy balance radiates against a clear sky colder than the air, derived from the air temperature and humidity -- what drives radiative cooling. The rendered sky does not change: it is the NN atmosphere&apos;s, or one blackbody at the air temperature. Off, the balance takes the sky the NN atmosphere&apos;s broadband network gives, clear or cloudy, or the air temperature.</source>
        <translation>地表能量平衡朝一个比空气更冷的晴空辐射，它由大气温度和湿度推导而来——这正是辐射冷却的成因。渲染的天空不受影响：它来自 NN 大气，或是大气温度下的单一黑体。关闭时，能量平衡采用 NN 大气宽带网络给出的天空（晴空与有云皆然），或大气温度。</translation>
    </message>
    <message>
        <source>Preset:</source>
        <translation>预设：</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>禁用</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>晴空</translation>
    </message>
    <message>
        <source>Turbulent Clear</source>
        <translation>湍流晴空</translation>
    </message>
    <message>
        <source>Urban Haze</source>
        <translation>城市霾</translation>
    </message>
    <message>
        <source>Fog</source>
        <translation>雾</translation>
    </message>
    <message>
        <source>Light Rain</source>
        <translation>小雨</translation>
    </message>
    <message>
        <source>Heavy Rain</source>
        <translation>大雨</translation>
    </message>
    <message>
        <source>Snow</source>
        <translation>雪</translation>
    </message>
    <message>
        <source>Haze</source>
        <translation>霾</translation>
    </message>
    <message>
        <source>(auto-detect)</source>
        <translation>（自动检测）</translation>
    </message>
    <message>
        <source>Directory of &lt;band&gt;_&lt;geom&gt;_&lt;net&gt;.safetensors files.
Leave empty to auto-detect.</source>
        <translation>存放 &lt;band&gt;_&lt;geom&gt;_&lt;net&gt;.safetensors 文件的目录。
留空则自动检测。</translation>
    </message>
    <message>
        <source>...</source>
        <translation type="vanished">...</translation>
    </message>
    <message>
        <source>Weather Parameters</source>
        <translation>天气参数</translation>
    </message>
    <message>
        <source>Mid-Latitude Summer (2)</source>
        <translation>中纬度夏季 (2)</translation>
    </message>
    <message>
        <source>Mid-Latitude Winter (3)</source>
        <translation>中纬度冬季 (3)</translation>
    </message>
    <message>
        <source>Rural (1)</source>
        <translation>乡村 (1)</translation>
    </message>
    <message>
        <source>Maritime (4)</source>
        <translation>海洋 (4)</translation>
    </message>
    <message>
        <source>Urban (5)</source>
        <translation>城市 (5)</translation>
    </message>
    <message>
        <source>Advection Fog (9)</source>
        <translation>平流雾 (9)</translation>
    </message>
    <message>
        <source>Radiation Fog (10)</source>
        <translation>辐射雾 (10)</translation>
    </message>
    <message>
        <source>Aerosol (IHAZE):</source>
        <translation>气溶胶 (IHAZE)：</translation>
    </message>
    <message>
        <source>Atmosphere</source>
        <translation>大气</translation>
    </message>
    <message>
        <source>Clear sky for the energy balance (Berdahl-Martin)</source>
        <translation>能量平衡采用晴空模型（Berdahl-Martin）</translation>
    </message>
    <message>
        <source>The surface energy balance radiates against a clear sky colder than the air, derived from the air temperature and humidity -- what drives radiative cooling. The rendered sky does not change: it is the NN atmosphere&apos;s, or one blackbody at the air temperature. Off, the balance takes the NN atmosphere&apos;s clear sky, or the air temperature.</source>
        <translation type="vanished">地表能量平衡朝一个比空气更冷的晴空辐射，它由大气温度和湿度推导而来——这正是辐射冷却的成因。渲染的天空不受影响：它来自 NN 大气，或是大气温度下的单一黑体。关闭时，能量平衡采用 NN 大气的晴空，或大气温度。</translation>
    </message>
    <message>
        <source> K</source>
        <translation> K</translation>
    </message>
    <message>
        <source>Temperature of the air itself. Without the NN atmosphere the rendered thermal sky is one blackbody at it; the energy balance convects with it, and with the clear sky on derives its sky from it.</source>
        <translation>空气本身的温度。不启用 NN 大气时，渲染的热天空是该温度下的单一黑体；能量平衡以它计算对流换热，启用晴空模型时还由它推导天空。</translation>
    </message>
    <message>
        <source>These live in the lighting parameters. With the network model below on and its model pack found, transmittance and path radiance come from it instead, and these remain the thermal-sky fallback.</source>
        <translation>这些属于光照参数。下方的神经网络模型启用且找到模型包时，透过率与路径辐亮度改由它给出，这里的值仅作为热天空的后备。</translation>
    </message>
    <message>
        <source>Neural network model (MODTRAN surrogate)</source>
        <translation>神经网络模型（MODTRAN 代理）</translation>
    </message>
    <message>
        <source>Use the network model</source>
        <translation>使用神经网络模型</translation>
    </message>
    <message>
        <source>Transmittance and path radiance come from the baked network lookup tables. A model pack must be available; without one the renderer falls back to the analytic terms above.</source>
        <translation>透过率与路径辐亮度取自预烘焙的网络查找表。需要提供模型包；没有模型包时渲染器会回退到上方的解析式参数。</translation>
    </message>
    <message>
        <source>Model pack:</source>
        <translation>模型包：</translation>
    </message>
    <message>
        <source>Choose the model pack directory</source>
        <translation>选择模型包目录</translation>
    </message>
    <message>
        <source>A named weather. Choosing one sets every parameter below; editing a parameter afterwards keeps the preset as the starting point and marks it edited.</source>
        <translation>命名的天气。选择后会设置下方所有参数；之后修改任一参数，预设仍作为起点，并标记为已修改。</translation>
    </message>
    <message>
        <source>Atmosphere model:</source>
        <translation>大气模式：</translation>
    </message>
    <message>
        <source>None (0)</source>
        <translation>无 (0)</translation>
    </message>
    <message>
        <source>Rain Cloud (6)</source>
        <translation>雨云 (6)</translation>
    </message>
    <message>
        <source>Cirrus (18)</source>
        <translation>卷云 (18)</translation>
    </message>
    <message>
        <source>MODTRAN&apos;s standard atmosphere profile: the temperature, pressure and gas columns with height.</source>
        <translation>MODTRAN 标准大气廓线：温度、气压与各气体柱随高度的分布。</translation>
    </message>
    <message>
        <source>MODTRAN&apos;s boundary-layer aerosol model, which sets how particles scatter and absorb near the ground.</source>
        <translation>MODTRAN 边界层气溶胶模型，决定近地面颗粒物如何散射与吸收。</translation>
    </message>
    <message>
        <source>MODTRAN&apos;s cloud or rain model, if any.</source>
        <translation>MODTRAN 的云或降雨模型（如有）。</translation>
    </message>
    <message>
        <source>Meteorological range: how far a dark object stays distinguishable against the horizon sky. Lower is hazier.</source>
        <translation>气象视距：暗目标在地平线天空背景下仍可分辨的最远距离。数值越小越浑浊。</translation>
    </message>
    <message>
        <source>Multiplies the profile&apos;s water-vapour column. Above 1 is a wetter atmosphere than the standard profile, which mostly matters in the infrared.</source>
        <translation>对廓线的水汽柱总量进行缩放。大于 1 表示比标准廓线更湿润，主要影响红外波段。</translation>
    </message>
    <message>
        <source>Relative humidity at the ground, as the network was trained on it.</source>
        <translation>地面相对湿度，与网络训练时的定义一致。</translation>
    </message>
    <message>
        <source> km</source>
        <translation> km</translation>
    </message>
    <message>
        <source>Rain rate:</source>
        <translation>降雨强度：</translation>
    </message>
    <message>
        <source> mm/h</source>
        <translation> mm/h</translation>
    </message>
    <message>
        <source>Ground temperature:</source>
        <translation>地表温度：</translation>
    </message>
    <message>
        <source> hPa</source>
        <translation> hPa</translation>
    </message>
    <message>
        <source>H₂O scale:</source>
        <translation>水汽缩放系数：</translation>
    </message>
    <message>
        <source>%1 (edited)</source>
        <translation>%1（已修改）</translation>
    </message>
    <message>
        <source>Select the atmosphere model pack directory</source>
        <translation>选择大气模型包目录</translation>
    </message>
    <message>
        <source>Cloud (ICLD):</source>
        <translation>云 (ICLD)：</translation>
    </message>
    <message>
        <source>Visibility:</source>
        <translation>能见度：</translation>
    </message>
    <message>
        <source>Pressure:</source>
        <translation>气压：</translation>
    </message>
</context>
<context>
    <name>BusyOverlay</name>
    <message>
        <source>%1 s elapsed</source>
        <translation>已用时 %1 秒</translation>
    </message>
</context>
<context>
    <name>CameraPanel</name>
    <message>
        <source>Camera</source>
        <translation>相机</translation>
    </message>
    <message>
        <source>Pose</source>
        <translation>位姿</translation>
    </message>
    <message>
        <source>Position:</source>
        <translation>位置：</translation>
    </message>
    <message>
        <source>Look at:</source>
        <translation>目标点：</translation>
    </message>
    <message>
        <source>Distance:</source>
        <translation>距离：</translation>
    </message>
    <message>
        <source>Lens</source>
        <translation>镜头</translation>
    </message>
    <message>
        <source>Vertical field of view:</source>
        <translation>垂直视场角：</translation>
    </message>
    <message>
        <source>°</source>
        <translation>°</translation>
    </message>
    <message>
        <source>Views</source>
        <translation>视角</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>重置视角</translation>
    </message>
    <message>
        <source>Camera trajectory</source>
        <translation>相机轨迹</translation>
    </message>
    <message>
        <source>Key time:</source>
        <translation>关键帧时间：</translation>
    </message>
    <message>
        <source>Key position:</source>
        <translation>关键帧位置：</translation>
    </message>
    <message>
        <source>Key look at:</source>
        <translation>关键帧注视点：</translation>
    </message>
    <message>
        <source>Capture pose</source>
        <translation>捕获姿态</translation>
    </message>
    <message>
        <source>Key the viewport&apos;s current camera at the clock&apos;s time. With a key selected, that key is replaced -- and moved to the clock&apos;s time.</source>
        <translation>在当前时钟时刻，以视口相机记录关键帧。若已选中关键帧，则替换它——并将其移到当前时钟时刻。</translation>
    </message>
    <message>
        <source>Add key</source>
        <translation>添加关键帧</translation>
    </message>
    <message>
        <source>Add a key at the clock&apos;s time from the fields below.</source>
        <translation>按下方字段，在当前时钟时刻添加关键帧。</translation>
    </message>
    <message>
        <source>Update key</source>
        <translation>更新关键帧</translation>
    </message>
    <message>
        <source>Replace the selected key with the fields below.</source>
        <translation>用下方字段替换选中的关键帧。</translation>
    </message>
    <message>
        <source>Delete key</source>
        <translation>删除关键帧</translation>
    </message>
    <message>
        <source>No keys</source>
        <translation>无关键帧</translation>
    </message>
    <message>
        <source>The camera trajectory drives the pose. A pose typed here lasts until the clock moves; capture it to keep it.</source>
        <translation>相机姿态由相机轨迹驱动。在此输入的姿态只保持到时钟移动为止；要保留它，请捕获姿态。</translation>
    </message>
    <message>
        <source>Front</source>
        <translation>前</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>后</translation>
    </message>
    <message>
        <source>Right</source>
        <translation>右</translation>
    </message>
    <message>
        <source>Left</source>
        <translation>左</translation>
    </message>
    <message>
        <source>Top</source>
        <translation>顶</translation>
    </message>
    <message>
        <source>Bottom</source>
        <translation>底</translation>
    </message>
    <message>
        <source>Right-drag orbits, middle-drag pans, the wheel zooms. W/A/S/D fly the camera, Q/E move it down and up.</source>
        <translation>右键拖动环绕，中键拖动平移，滚轮缩放视距。W/A/S/D 自由飞行，Q/E 下降与上升。</translation>
    </message>
</context>
<context>
    <name>Commands</name>
    <message>
        <source>Transform Node</source>
        <translation>变换节点</translation>
    </message>
    <message numerus="yes">
        <source>Transform %n Node(s)</source>
        <translation>
            <numerusform>变换 %n 个节点</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n Object(s)</source>
        <translation>
            <numerusform>粘贴 %n 个物体</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete %n Object(s)</source>
        <translation>
            <numerusform>删除 %n 个物体</numerusform>
        </translation>
    </message>
    <message>
        <source>Modify Material</source>
        <translation>修改材质</translation>
    </message>
    <message>
        <source>Change Selection</source>
        <translation>更改选择</translation>
    </message>
</context>
<context>
    <name>ComparisonPanel</name>
    <message>
        <source>Comparison</source>
        <translation>比对</translation>
    </message>
    <message>
        <source>Load reference...</source>
        <translation type="vanished">载入参考...</translation>
    </message>
    <message>
        <source>Compare with the current frame</source>
        <translation type="vanished">与当前帧比对</translation>
    </message>
    <message>
        <source>No reference loaded. An EXR of a measurement, or of another render.</source>
        <translation>尚未载入参考。可以是一次实测的 EXR，也可以是另一次渲染的。</translation>
    </message>
    <message numerus="yes">
        <source>%1: %2 × %3, %n channel(s).</source>
        <translation>
            <numerusform>%1：%2 × %3，%n 个通道。</numerusform>
        </translation>
    </message>
    <message>
        <source>Load Reference Image</source>
        <translation>载入参考图像</translation>
    </message>
    <message>
        <source>Load a reference, then compare.</source>
        <translation>先载入参考，再进行比对。</translation>
    </message>
    <message>
        <source>Load reference image</source>
        <translation type="vanished">载入参考图像</translation>
    </message>
    <message>
        <source>OpenEXR (*.exr);;All files (*)</source>
        <translation>OpenEXR (*.exr);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Could not read %1.</source>
        <translation>无法读取 %1。</translation>
    </message>
    <message>
        <source>Load Reference...</source>
        <translation>载入参考……</translation>
    </message>
    <message>
        <source>An EXR of a measurement, or of another render.</source>
        <translation>实测数据或另一次渲染的 EXR。</translation>
    </message>
    <message>
        <source>Channel:</source>
        <translation>通道：</translation>
    </message>
    <message>
        <source>Compare with Current Frame</source>
        <translation>与当前帧比对</translation>
    </message>
    <message>
        <source>Read the frame on screen now. A path-traced frame is still converging, so compare once it has the samples you want.</source>
        <translation>读取屏幕上的当前帧。路径追踪的画面仍在收敛，请在达到所需采样数后再比对。</translation>
    </message>
    <message>
        <source>Red: the render is brighter. Blue: it is darker. Black: they agree. Scaled to the 99th percentile of the difference.</source>
        <translation>红：渲染更亮。蓝：渲染更暗。黑：两者一致。按差值的第 99 百分位缩放。</translation>
    </message>
    <message>
        <source>Reference mean:</source>
        <translation>参考均值：</translation>
    </message>
    <message>
        <source>Bias:</source>
        <translation>偏差：</translation>
    </message>
    <message>
        <source>RMSE:</source>
        <translation>RMSE：</translation>
    </message>
    <message>
        <source>95th percentile:</source>
        <translation>第 95 百分位：</translation>
    </message>
    <message>
        <source>Worst pixel:</source>
        <translation>最差像素：</translation>
    </message>
    <message>
        <source>The render minus the reference, so positive means brighter.</source>
        <translation>渲染值减参考值，正值表示更亮。</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>The frame is %1 × %2 and the reference is %3 × %4. Match the render resolution to the reference rather than resampling either -- what a resampling does to a radiance belongs to whoever made the measurement.</source>
        <translation>当前帧为 %1 × %2，参考图为 %3 × %4。请让渲染分辨率与参考图一致，而不要对任一方重采样——重采样会如何改变辐亮度，应由测量者决定。</translation>
    </message>
    <message numerus="yes">
        <source>The frame has %n channel(s), so %1 has no counterpart in it.</source>
        <translation>
            <numerusform>当前帧只有 %n 个通道，%1 在其中没有对应通道。</numerusform>
        </translation>
    </message>
    <message>
        <source>Against %1, channel %2:</source>
        <translation>与 %1 比对，通道 %2：</translation>
    </message>
    <message>
        <source>%1 (%2%)</source>
        <translation>%1（%2%）</translation>
    </message>
    <message>
        <source>%1: %2 x %3, %4 channel(s).</source>
        <translation type="vanished">%1：%2 x %3，%4 个通道。</translation>
    </message>
    <message>
        <source>Reference loaded. Compare to read the current frame.</source>
        <translation>参考已载入。点击比对以读取当前帧。</translation>
    </message>
    <message>
        <source>The frame is %1 x %2 and the reference is %3 x %4. Match the render resolution to the reference rather than resampling either -- what a resampling does to a radiance belongs to whoever made the measurement.</source>
        <translation type="vanished">当前帧为 %1 x %2，参考为 %3 x %4。请把渲染分辨率调整为与参考一致，而不要对任何一方重采样——重采样对辐亮度做了什么，应由做测量的人来决定。</translation>
    </message>
    <message>
        <source>That channel is not in both images.</source>
        <translation>该通道并非两幅图像都有。</translation>
    </message>
    <message>
        <source>Against %1, channel %2:
  reference mean  %3
  bias            %4  (%5%)
  RMSE            %6
  95th percentile %7
  worst pixel     %8
Bias is the render minus the reference, so positive means brighter.</source>
        <translation type="vanished">对照 %1，通道 %2：
  参考均值    %3
  偏差        %4  (%5%)
  RMSE        %6
  95 分位     %7
  最差像素    %8
偏差为渲染减去参考，因此为正表示更亮。</translation>
    </message>
</context>
<context>
    <name>ConfigManager</name>
    <message>
        <source>Cannot open file for writing: %1</source>
        <translation>无法写入文件: %1</translation>
    </message>
</context>
<context>
    <name>DebugVisualizationPanel</name>
    <message>
        <source>Debug</source>
        <translation>调试</translation>
    </message>
    <message>
        <source>Debug Mode</source>
        <translation>调试模式</translation>
    </message>
    <message>
        <source>Pixel Inspection</source>
        <translation>像素检查</translation>
    </message>
    <message>
        <source>Position:</source>
        <translation>位置：</translation>
    </message>
    <message>
        <source>Value:</source>
        <translation>数值：</translation>
    </message>
    <message>
        <source>Hover or click the viewport with a debug mode active. Coordinates are device pixels, matching the render target.
Help ▸ Reading Debug Output explains the colour encodings.</source>
        <translation>启用调试模式后，在视口中悬停或点击即可读数。坐标为设备像素，与渲染目标一致。
颜色编码的含义见「帮助 ▸ 调试输出判读」。</translation>
    </message>
    <message>
        <source>Sun column: 0 is the whole day, higher numbers are the individual hours a solve with a shadow memory remembers.</source>
        <translation>太阳列：0 表示全天，更大的数字对应带阴影记忆的求解所记住的各个时刻。</translation>
    </message>
    <message>
        <source>Whole day</source>
        <translation>全天</translation>
    </message>
    <message>
        <source>Hour </source>
        <translation>小时 </translation>
    </message>
    <message>
        <source>%1, %2 px</source>
        <translation>%1, %2 px</translation>
    </message>
    <message>
        <source>read failed</source>
        <translation>读取失败</translation>
    </message>
    <message>
        <source>Normal</source>
        <translation>常规</translation>
    </message>
</context>
<context>
    <name>DisplayEnhancementPanel</name>
    <message>
        <source>4x4</source>
        <translation type="vanished">4×4</translation>
    </message>
    <message>
        <source>Display Enhancement</source>
        <translation>显示增强</translation>
    </message>
    <message>
        <source>Enable display enhancement</source>
        <translation>启用显示增强</translation>
    </message>
    <message>
        <source>The only tone mapping the viewport has. An infrared render sits far below the displayable range and is black without it. Affects the viewport and saved screenshots; exported images keep their raw values.</source>
        <translation>视口里唯一的色调映射。红外渲染的量级远低于可显示范围，不开它就是一片黑。影响视口与保存的截图；导出的图像保留原始数值。</translation>
    </message>
    <message>
        <source>Display Settings</source>
        <translation>显示设置</translation>
    </message>
    <message>
        <source>Contrast:</source>
        <translation>对比度：</translation>
    </message>
    <message>
        <source>Linear stretch (recommended)</source>
        <translation>线性拉伸（推荐）</translation>
    </message>
    <message>
        <source>Histogram equalization</source>
        <translation>直方图均衡</translation>
    </message>
    <message>
        <source>CLAHE (local)</source>
        <translation>CLAHE（局部）</translation>
    </message>
    <message>
        <source>How the render&apos;s range is mapped to the screen.
Linear and equalization map the whole image the same way, so equal temperatures stay equally bright — what a thermogram needs.
CLAHE maps each tile separately: more local detail, but brightness no longer tells you temperature.</source>
        <translation>渲染结果的范围如何映射到屏幕。
线性与均衡对整幅图用同一套映射，相同温度就保持相同亮度——热图需要的正是这一点。
CLAHE 对每个分块单独映射：局部细节更好，但亮度不再代表温度。</translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation>调色板：</translation>
    </message>
    <message>
        <source>Greyscale (white-hot)</source>
        <translation>灰度（白热）</translation>
    </message>
    <message>
        <source>Inverted (black-hot)</source>
        <translation>反相（黑热）</translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation>铁红</translation>
    </message>
    <message>
        <source>Rainbow (false colour)</source>
        <translation>彩虹（伪彩色）</translation>
    </message>
    <message>
        <source>Viridis (perceptually uniform)</source>
        <translation>Viridis（感知均匀）</translation>
    </message>
    <message>
        <source>Colouring only — it changes no contrast.
Anything but greyscale replaces the image&apos;s own colour, which is what false colour means.</source>
        <translation>仅着色，不改变任何对比度。
除灰度外都会替换图像本身的颜色——伪彩色就是这个意思。</translation>
    </message>
    <message>
        <source>Range window:</source>
        <translation>范围窗口：</translation>
    </message>
    <message>
        <source>to</source>
        <translation>至</translation>
    </message>
    <message>
        <source>Low percentile of the range to map from. Above zero, so a single cold pixel does not decide what the rest of the image looks like.</source>
        <translation>映射范围下端所取的百分位。取大于零的值，免得单个冷像素决定其余画面的样子。</translation>
    </message>
    <message>
        <source>High percentile of the range to map to. Below 100 for the same reason.</source>
        <translation>映射范围上端所取的百分位。低于 100，理由同上。</translation>
    </message>
    <message>
        <source>Clip limit:</source>
        <translation>对比度截断：</translation>
    </message>
    <message>
        <source>How far equalization may push contrast.
1.0 = no clipping (full equalization)
2.0-4.0 = typical range for infrared</source>
        <translation>均衡最多能把对比度推到多高。
1.0 = 不裁剪（完全均衡）
2.0-4.0 = 红外常用范围</translation>
    </message>
    <message>
        <source>Tile grid:</source>
        <translation>分块网格：</translation>
    </message>
    <message>
        <source>4 × 4 tiles</source>
        <translation>4 × 4 块</translation>
    </message>
    <message>
        <source>8 × 8 tiles (default)</source>
        <translation>8 × 8 块（默认）</translation>
    </message>
    <message>
        <source>16 × 16 tiles</source>
        <translation>16 × 16 块</translation>
    </message>
    <message>
        <source>32 × 32 tiles</source>
        <translation>32 × 32 块</translation>
    </message>
    <message>
        <source>How many tiles CLAHE divides the image into, per axis.
More tiles = more local contrast.
Fewer tiles = more global contrast.</source>
        <translation>CLAHE 在每个方向上将图像分成多少块。
块越多 = 局部对比度越强。
块越少 = 越接近全局对比度。</translation>
    </message>
    <message>
        <source>Tile size:</source>
        <translation type="vanished">分块大小：</translation>
    </message>
    <message>
        <source>8x8 (default)</source>
        <translation type="vanished">8×8（默认）</translation>
    </message>
    <message>
        <source>16x16</source>
        <translation type="vanished">16×16</translation>
    </message>
    <message>
        <source>32x32</source>
        <translation type="vanished">32×32</translation>
    </message>
    <message>
        <source>Number of contextual tiles.
Smaller tiles = more local contrast.
Larger tiles = more global contrast.</source>
        <translation type="vanished">上下文分块的数量。
分块越小，局部对比度越强。
分块越大，整体对比度越强。</translation>
    </message>
    <message>
        <source>Processing mode</source>
        <translation>处理方式</translation>
    </message>
    <message>
        <source>Luminance only (recommended)</source>
        <translation>仅亮度通道（推荐）</translation>
    </message>
    <message>
        <source>Map the luminance and scale the channels by the result,
preserving colour information.</source>
        <translation>映射亮度，再按结果缩放各通道，
保留颜色信息。</translation>
    </message>
    <message>
        <source>Map each RGB channel independently.
May cause colour shifts.</source>
        <translation>对 RGB 各通道独立映射。
可能造成偏色。</translation>
    </message>
    <message>
        <source>All channels</source>
        <translation>所有通道</translation>
    </message>
</context>
<context>
    <name>DisplayMappingPanel</name>
    <message>
        <source>Display Mapping</source>
        <translation>显示映射</translation>
    </message>
    <message>
        <source>The only tone mapping the viewport has. An infrared render sits far below the displayable range and is black without it. The mapping is saved in the scene file and the PNG beside every EXR uses it too; the EXR and the readouts keep their raw values.</source>
        <translation>视口里唯一的色调映射。红外渲染的量级远低于可显示范围，不映射就是一片黑。该映射随场景文件保存，每个 EXR 旁的 PNG 也使用它；EXR 与读数保留原始数值。</translation>
    </message>
    <message>
        <source>Auto: the camera&apos;s own display</source>
        <translation>自动：相机自带的显示</translation>
    </message>
    <message>
        <source>Auto: Local (colour image)</source>
        <translation>自动：局部色调映射（彩色图像）</translation>
    </message>
    <message>
        <source>Auto: Scale (band)</source>
        <translation>自动：缩放（波段）</translation>
    </message>
    <message>
        <source>Display Settings</source>
        <translation>显示设置</translation>
    </message>
    <message>
        <source>Tone operator:</source>
        <translation>色调算子：</translation>
    </message>
    <message>
        <source>How the render&apos;s range is mapped to the screen.
Auto: Local for a colour image, Scale for a band.
Scale, Fixed and Equalize map the whole image the same way, so equal values stay equally bright — what a thermogram needs.
Local and CLAHE are not monotone across the frame: read no radiance or temperature off them.
The EXR and the readouts are unaffected. The PNG beside every EXR uses the same mapping, except CLAHE, which the PNG writes as Equalize.</source>
        <translation>渲染结果的范围如何映射到屏幕。
自动：彩色图像用局部色调映射，波段用缩放。
缩放、固定曝光与直方图均衡对整幅图用同一套映射，相同数值就保持相同亮度——热图需要的正是这一点。
局部色调映射与 CLAHE 在整幅画面上不是单调的：不要从中读取辐亮度或温度。
EXR 与读数不受影响。每个 EXR 旁的 PNG 使用同一映射，唯独 CLAHE，PNG 按直方图均衡写出。</translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation>调色板：</translation>
    </message>
    <message>
        <source>Colouring only — it changes no contrast.
Anything but greyscale replaces the image&apos;s own colour, which is what false colour means.</source>
        <translation>仅着色，不改变任何对比度。
除灰度外都会替换图像本身的颜色——伪彩色就是这个意思。</translation>
    </message>
    <message>
        <source>Exposure:</source>
        <translation>曝光：</translation>
    </message>
    <message>
        <source>Fixed exposure: the multiplier on radiance. 1 shows the raw radiance, with 1.0 as white.</source>
        <translation>固定曝光：辐亮度的倍率。1 表示原始辐亮度，1.0 显示为白色。</translation>
    </message>
    <message>
        <source>Contrast:</source>
        <translation>对比度：</translation>
    </message>
    <message>
        <source>Local, colour image: the largest brightest-to-darkest ratio of the large-scale lighting that is kept on screen.</source>
        <translation>局部色调映射、彩色图像：屏幕上保留的大尺度光照最亮与最暗之比的上限。</translation>
    </message>
    <message>
        <source>Range window:</source>
        <translation>范围窗口：</translation>
    </message>
    <message>
        <source>to</source>
        <translation>至</translation>
    </message>
    <message>
        <source>Low percentile of the range to map from. Above zero, so a single cold pixel does not decide what the rest of the image looks like.</source>
        <translation>映射范围下端所取的百分位。取大于零的值，免得单个冷像素决定其余画面的样子。</translation>
    </message>
    <message>
        <source>High percentile of the range to map to. Below 100 for the same reason.</source>
        <translation>映射范围上端所取的百分位。低于 100，理由同上。</translation>
    </message>
    <message>
        <source>Clip limit:</source>
        <translation>对比度截断：</translation>
    </message>
    <message>
        <source>How far equalization may push contrast.
1.0 = no clipping (full equalization)
2.0-4.0 = typical range for infrared</source>
        <translation>均衡最多能把对比度推到多高。
1.0 = 不裁剪（完全均衡）
2.0-4.0 = 红外常用范围</translation>
    </message>
    <message>
        <source>Tile grid:</source>
        <translation>分块网格：</translation>
    </message>
    <message>
        <source>4 × 4 tiles</source>
        <translation>4 × 4 块</translation>
    </message>
    <message>
        <source>8 × 8 tiles (default)</source>
        <translation>8 × 8 块（默认）</translation>
    </message>
    <message>
        <source>16 × 16 tiles</source>
        <translation>16 × 16 块</translation>
    </message>
    <message>
        <source>32 × 32 tiles</source>
        <translation>32 × 32 块</translation>
    </message>
    <message>
        <source>How many tiles CLAHE divides the image into, per axis.
More tiles = more local contrast.
Fewer tiles = more global contrast.</source>
        <translation>CLAHE 在每个方向上将图像分成多少块。
块越多 = 局部对比度越强。
块越少 = 越接近全局对比度。</translation>
    </message>
    <message>
        <source>Processing mode</source>
        <translation>处理方式</translation>
    </message>
    <message>
        <source>Luminance only (recommended)</source>
        <translation>仅亮度通道（推荐）</translation>
    </message>
    <message>
        <source>Map the luminance and scale the channels by the result,
preserving colour information.</source>
        <translation>映射亮度，再按结果缩放各通道，
保留颜色信息。</translation>
    </message>
    <message>
        <source>All channels</source>
        <translation>所有通道</translation>
    </message>
    <message>
        <source>Map each RGB channel independently.
May cause colour shifts.</source>
        <translation>对 RGB 各通道独立映射。
可能造成偏色。</translation>
    </message>
</context>
<context>
    <name>FusionExportDialog</name>
    <message>
        <source>Default reference pairs</source>
        <translation>默认参考相机配对</translation>
    </message>
    <message>
        <source>Explicit pairs</source>
        <translation>显式配对</translation>
    </message>
    <message>
        <source>source &gt; target; source &gt; target</source>
        <translation>源相机 &gt; 目标相机；源相机 &gt; 目标相机</translation>
    </message>
    <message>
        <source>TOML (*.toml)</source>
        <translation>TOML 文件 (*.toml)</translation>
    </message>
    <message>
        <source>Use source &gt; target for each pair.</source>
        <translation>请以“源相机 &gt; 目标相机”填写每组配对。</translation>
    </message>
    <message>
        <source>Removed camera and its pairs.</source>
        <translation>已移除相机及其关联配对。</translation>
    </message>
    <message>
        <source>Remove Camera</source>
        <translation>移除相机</translation>
    </message>
    <message>
        <source>Remove camera &apos;%1&apos; and every pair that uses it?</source>
        <translation>移除相机“%1”及所有使用它的配对？</translation>
    </message>
    <message>
        <source>Completing publication...</source>
        <translation>正在完成发布…</translation>
    </message>
    <message>
        <source>Capturing %1 (%2 of %3)...</source>
        <translation>正在采集 %1（第 %2 / %3 台）……</translation>
    </message>
    <message>
        <source>Computing correspondences from %1...</source>
        <translation>正在计算 %1 的对应关系……</translation>
    </message>
    <message>
        <source>Ready to publish...</source>
        <translation>准备发布……</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <source>Sample ID:</source>
        <translation>样本 ID：</translation>
    </message>
    <message>
        <source>Output:</source>
        <translation>输出：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <source>Add camera</source>
        <translation>添加相机</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Reference camera:</source>
        <translation>参考相机：</translation>
    </message>
    <message>
        <source>Pairs:</source>
        <translation>配对：</translation>
    </message>
    <message>
        <source>Which cameras get correspondences: each camera against the reference, or the pairs listed below.</source>
        <translation>哪些相机之间计算对应关系：每台相机与参考相机，或下方列出的配对。</translation>
    </message>
    <message>
        <source>Load rig...</source>
        <translation>加载相机组…</translation>
    </message>
    <message>
        <source>Save rig...</source>
        <translation>保存相机组…</translation>
    </message>
    <message>
        <source>Camera ID:</source>
        <translation>相机 ID：</translation>
    </message>
    <message>
        <source>X (world units):</source>
        <translation>X（世界单位）：</translation>
    </message>
    <message>
        <source>Y (world units):</source>
        <translation>Y（世界单位）：</translation>
    </message>
    <message>
        <source>Z (world units):</source>
        <translation>Z（世界单位）：</translation>
    </message>
    <message>
        <source>Pitch (degrees):</source>
        <translation>俯仰（度）：</translation>
    </message>
    <message>
        <source>Yaw (degrees):</source>
        <translation>偏航（度）：</translation>
    </message>
    <message>
        <source>Roll (degrees):</source>
        <translation>滚转（度）：</translation>
    </message>
    <message>
        <source>Preview selected camera</source>
        <translation>预览选中的相机</translation>
    </message>
    <message>
        <source>Export</source>
        <translation>导出</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Rig</source>
        <translation>相机组</translation>
    </message>
    <message>
        <source>Camera</source>
        <translation type="vanished">相机</translation>
    </message>
    <message>
        <source>Could not write the rig.</source>
        <translation>无法写入相机组。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Stopping before publication...</source>
        <translation>正在停止，尚未发布…</translation>
    </message>
    <message>
        <source>Fusion Dataset Export</source>
        <translation>融合数据集导出</translation>
    </message>
    <message>
        <source>Also export undistorted images and coordinate maps</source>
        <translation>同时导出去畸变图像和坐标映射</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation>已保存 %1</translation>
    </message>
    <message>
        <source>Output directory</source>
        <translation>输出目录</translation>
    </message>
    <message>
        <source>Load rig</source>
        <translation>加载相机组</translation>
    </message>
    <message>
        <source>Save rig</source>
        <translation>保存相机组</translation>
    </message>
</context>
<context>
    <name>HelpDialog</name>
    <message>
        <source>Quantiloom Help</source>
        <translation>Quantiloom 帮助</translation>
    </message>
    <message>
        <source>Keyboard Shortcuts</source>
        <translation>快捷键</translation>
    </message>
    <message>
        <source>Debug Output</source>
        <translation>调试输出</translation>
    </message>
    <message>
        <source>Menu and toolbar</source>
        <translation>菜单与工具栏</translation>
    </message>
    <message>
        <source>Viewport</source>
        <translation>视口</translation>
    </message>
    <message>
        <source>This page is generated from the shortcuts the application actually registers, so it cannot drift out of date.</source>
        <translation>本页由程序实际注册的快捷键生成，因此不会与实现脱节。</translation>
    </message>
</context>
<context>
    <name>HyperspectralExportDialog</name>
    <message>
        <source>ENVI BSQ (band sequential)</source>
        <translation>ENVI BSQ（按波段顺序）</translation>
    </message>
    <message>
        <source>ENVI BIL (band interleaved by line)</source>
        <translation>ENVI BIL（按行交织）</translation>
    </message>
    <message>
        <source>ENVI BIP (band interleaved by pixel)</source>
        <translation>ENVI BIP（按像素交织）</translation>
    </message>
    <message>
        <source>GeoTIFF</source>
        <translation>GeoTIFF</translation>
    </message>
    <message>
        <source>OpenEXR (spectral, one channel per band)</source>
        <translation>OpenEXR（光谱布局，每波段一个通道）</translation>
    </message>
    <message>
        <source>Render Hyperspectral Cube</source>
        <translation>渲染高光谱立方体</translation>
    </message>
    <message>
        <source>Traces every band to completion and streams the result to disk. This is an offline render on a device of its own — the viewport keeps working, and the two share the GPU.</source>
        <translation>把每个波段都渲染到收敛，并把结果流式写入磁盘。这是在独立设备上的离线渲染——视口仍可继续使用，两者共享 GPU。</translation>
    </message>
    <message>
        <source>Wavelength Range</source>
        <translation>波长范围</translation>
    </message>
    <message>
        <source> nm</source>
        <translation> nm</translation>
    </message>
    <message>
        <source>Stopping after the current band...</source>
        <translation>当前波段完成后停止……</translation>
    </message>
    <message>
        <source>From:</source>
        <translation>起始：</translation>
    </message>
    <message>
        <source>To:</source>
        <translation>终止：</translation>
    </message>
    <message>
        <source>Step:</source>
        <translation>步长：</translation>
    </message>
    <message>
        <source>Output</source>
        <translation>输出</translation>
    </message>
    <message>
        <source>Samples per pixel, per band. Every band is traced to this count, so the total cost scales with the band count too.</source>
        <translation>每波段每像素的采样数。每个波段都渲染到该数值，因此总耗时还会随波段数增长。</translation>
    </message>
    <message>
        <source>Samples per band:</source>
        <translation>每波段采样数：</translation>
    </message>
    <message>
        <source>Format:</source>
        <translation>格式：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览……</translation>
    </message>
    <message>
        <source>Base name:</source>
        <translation>输出基名：</translation>
    </message>
    <message>
        <source>Also save each band as EXR</source>
        <translation>同时把每个波段另存为 EXR</translation>
    </message>
    <message>
        <source>Writes one image per band beside the cube, for inspecting a single wavelength. Multiplies the output size by the band count.</source>
        <translation>在立方体旁为每个波段各写一张图，便于查看单一波长。输出体积会乘以波段数。</translation>
    </message>
    <message>
        <source>Render</source>
        <translation>渲染</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>A cube render cannot be interrupted. This window can be closed once it has finished.</source>
        <translation type="vanished">立方体渲染无法中断。渲染完成后才能关闭此窗口。</translation>
    </message>
    <message numerus="yes">
        <source>%n band(s) — each traced to completion</source>
        <translation>
            <numerusform>%n 个波段 — 每个都渲染到收敛</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n band(s) — a cube needs at least two; widen the range or shorten the step.</source>
        <translation>
            <numerusform>%n 个波段 — 立方体至少需要两个波段；请扩大范围或减小步长。</numerusform>
        </translation>
    </message>
    <message>
        <source>Cube Output Base Name</source>
        <translation>立方体输出基名</translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation>所有文件 (*)</translation>
    </message>
    <message>
        <source>Could not serialise the current document.</source>
        <translation>无法序列化当前文档。</translation>
    </message>
    <message>
        <source>Preparing — compiling shaders and loading the scene...</source>
        <translation>准备中 — 正在编译着色器并加载场景……</translation>
    </message>
    <message>
        <source>The document is not valid TOML: %1</source>
        <translation>文档不是有效的 TOML：%1</translation>
    </message>
    <message>
        <source>Band %1 of %2 — about %3 remaining</source>
        <translation>第 %1 / %2 波段 — 约剩余 %3</translation>
    </message>
    <message>
        <source>Band %1 of %2 — about %3 s remaining</source>
        <translation type="vanished">第 %1 / %2 波段 — 约剩余 %3 秒</translation>
    </message>
    <message>
        <source>The render failed: %1</source>
        <translation>渲染失败：%1</translation>
    </message>
    <message>
        <source>Cube written.</source>
        <translation>立方体已写出。</translation>
    </message>
    <message>
        <source>Cube render stopped.</source>
        <translation>立方体渲染已停止。</translation>
    </message>
    <message>
        <source>Cube Render Failed</source>
        <translation>立方体渲染失败</translation>
    </message>
</context>
<context>
    <name>LightingPanel</name>
    <message>
        <source>Lighting</source>
        <translation>光照</translation>
    </message>
    <message>
        <source>No spectrum chosen</source>
        <translation>未选择光谱文件</translation>
    </message>
    <message>
        <source>This spectral mode needs an illuminant spectrum. Without one the render is black — the renderer will not substitute a standard spectrum, because a scene that acquired one silently would report radiance nobody asked for.</source>
        <translation type="vanished">该光谱模式需要光源光谱。没有光源则渲染为全黑——渲染器不会自行代入标准光谱，因为悄悄获得光谱的场景会报出无人要求的辐亮度。</translation>
    </message>
    <message>
        <source>ASTM G-173 spans %1–%2 nm but this mode renders %3–%4 nm. The spectrum is held flat at its last value across the gap rather than left dark, so the result will look reasonable and mean nothing.</source>
        <translation>ASTM G-173 覆盖 %1–%2 nm，而本模式渲染 %3–%4 nm。缺口部分不会置零，而是按曲线最后一个值压平延伸，因此结果看起来合理，实则毫无意义。</translation>
    </message>
    <message>
        <source>Equal energy is defined at unit luminance, so normalising it divides by 1 and changes nothing.</source>
        <translation>等能光源本身就定义在单位亮度上，归一化相当于除以 1，不产生任何变化。</translation>
    </message>
    <message>
        <source>None — sun and sky off</source>
        <translation>无 — 关闭太阳与天空</translation>
    </message>
    <message>
        <source>Choose an Illuminant Spectrum</source>
        <translation>选择光源光谱</translation>
    </message>
    <message>
        <source>Spectrum files (*.csv *.txt *.dat);;All Files (*)</source>
        <translation>光谱文件 (*.csv *.txt *.dat);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Sun Direction</source>
        <translation>太阳方向</translation>
    </message>
    <message>
        <source>Azimuth:</source>
        <translation>方位角:</translation>
    </message>
    <message>
        <source>Elevation:</source>
        <translation>仰角:</translation>
    </message>
    <message>
        <source>Compass bearing of the sun: 0° is north (+Z), 90° is east (+X), 180° south, 270° west.</source>
        <translation>太阳的罗盘方位：0° 为北（+Z），90° 为东（+X），180° 为南，270° 为西。</translation>
    </message>
    <message>
        <source>Height of the sun above the horizon: 0° on the horizon, 90° overhead.</source>
        <translation>太阳在地平线以上的高度角：0° 在地平线上，90° 在头顶。</translation>
    </message>
    <message>
        <source>Illuminant</source>
        <translation>光源</translation>
    </message>
    <message>
        <source>None — RGB radiance only</source>
        <translation>无 — 仅用 RGB 辐亮度</translation>
    </message>
    <message>
        <source>Equal energy (CIE E)</source>
        <translation type="vanished">等能光源（CIE E）</translation>
    </message>
    <message>
        <source>ASTM G-173 (bundled)</source>
        <translation>ASTM G-173（内置）</translation>
    </message>
    <message>
        <source>From file...</source>
        <translation>从文件选择……</translation>
    </message>
    <message>
        <source>The sun&apos;s spectrum, as distinct from the RGB radiance above. The quantitative spectral modes need one to render anything at all.</source>
        <translation type="vanished">太阳的光谱，区别于上方的 RGB 辐亮度。量化光谱模式必须有它才能渲染出任何东西。</translation>
    </message>
    <message>
        <source>Choose Spectrum...</source>
        <translation>选择光谱……</translation>
    </message>
    <message>
        <source>Normalise to unit luminance</source>
        <translation>归一化到单位亮度</translation>
    </message>
    <message>
        <source>Sun and Sky Strength</source>
        <translation>太阳与天空强度</translation>
    </message>
    <message>
        <source>ASTM G-173 is an absolute spectrum — 900 W/m² direct, 1000 W/m² global. Normalising divides both curves by the sun&apos;s luminance (%1) and discards the absolute scale this mode exists to report. The spectral path is already exposed for it; use display mapping if the viewport reads dark.</source>
        <translation>ASTM G-173 是绝对光谱——直射 900 W/m²，总辐射 1000 W/m²。归一化会把两条曲线同时除以太阳亮度（%1），丢弃本模式本就要报告的绝对量级。光谱路径的曝光已经与之匹配；若视口偏暗，请改用显示映射。</translation>
    </message>
    <message>
        <source>This spectral mode has no illuminant spectrum, but the sun or sky strength is not zero. Without a spectrum they light nothing — the renderer will not substitute a standard spectrum, and the command-line renderer refuses the scene. Choose a spectrum to light it, or set both strengths to 0 for a scene lit only by its own emissive materials.</source>
        <translation type="vanished">该光谱模式没有光源光谱，但太阳或天空强度不为零。没有光谱，它们不会照亮任何东西——渲染器不会自行代入标准光谱，命令行渲染器也会拒绝该场景。请选择一条光谱来照明，或将两者强度都设为 0，让场景只由自身的自发光材质照明。</translation>
    </message>
    <message>
        <source>This mode multiplies the illuminant&apos;s colour in directly, and un-normalised ASTM G-173 is about %1× the display range — the frame will be white almost everywhere. Normalise it here; the absolute scale only means something in the quantitative spectral modes.</source>
        <translation>本模式会直接乘上光源颜色，而未归一化的 ASTM G-173 约为显示范围的 %1 倍——画面几乎全白。此处请勾选归一化；绝对量级只在量化光谱模式下才有意义。</translation>
    </message>
    <message>
        <source>Equal energy (CIE E, flat spectrum)</source>
        <translation>等能光源（CIE E，平坦光谱）</translation>
    </message>
    <message>
        <source>The sun&apos;s spectrum, as distinct from the RGB radiance above. The spectral modes light the scene only through one; there, None switches the sun and sky off, for a scene lit by its own emissive materials.</source>
        <translation>太阳的光谱，区别于上方的 RGB 辐亮度。光谱模式只通过光谱照明场景；在这些模式下，“无”会关闭太阳与天空，适用于只由自身自发光材质照明的场景。</translation>
    </message>
    <message>
        <source>Published reference spectra are relative, so their absolute level is arbitrary. Both curves scale by the sun&apos;s luminance, which keeps the sun-to-sky ratio the measurement actually recorded.

Whether it is right depends on the render mode. RGB and the preview bands multiply the illuminant&apos;s colour in directly and need an absolute spectrum normalised or the frame is white; the quantitative spectral modes integrate per wavelength, are already exposed for it, and are the reason to keep the absolute scale. It is picked for you when the mode or the illuminant changes, and you can still override it.</source>
        <translation>已发表的参考光谱都是相对光谱，绝对量级是任意的。两条曲线按太阳亮度同时缩放，从而保留测量真正记录下来的日天比。

该不该用取决于渲染模式。RGB 和预览波段会直接乘上光源颜色，绝对光谱必须归一化，否则画面全白；量化光谱模式按波长积分，曝光本就与之匹配，正是保留绝对量级的理由。切换模式或光源时会为你自动选择，你仍可自行覆盖。</translation>
    </message>
    <message>
        <source>Radiance</source>
        <translation type="vanished">辐射度</translation>
    </message>
    <message>
        <source>Sun:</source>
        <translation>太阳:</translation>
    </message>
    <message>
        <source>Sky:</source>
        <translation>天空:</translation>
    </message>
    <message>
        <source> W/m²</source>
        <translation> W/m²</translation>
    </message>
    <message>
        <source> W/m²/sr</source>
        <translation> W/m²/sr</translation>
    </message>
    <message>
        <source>Irradiance on a surface facing the sun, per RGB channel. The sun is a point light, so this is not the radiance of its disc, which would be about 15,000 times larger.</source>
        <translation>正对太阳的表面所受的辐照度，按 RGB 通道计。太阳按点光源处理，所以这不是日盘的辐亮度——后者约大 15,000 倍。</translation>
    </message>
    <message>
        <source>Radiance of the uniform sky, per RGB channel.</source>
        <translation>均匀天空的辐亮度，按 RGB 通道计。</translation>
    </message>
    <message>
        <source>Environment Map (IBL)</source>
        <translation>环境贴图 (IBL)</translation>
    </message>
    <message>
        <source>Light the scene from the environment map</source>
        <translation>用环境贴图照亮场景</translation>
    </message>
    <message>
        <source>Off means the map contributes no light at all — not that it is replaced by another sky. What a ray sees when it misses the scene is the sky radiance above, either way.</source>
        <translation>关闭表示这张贴图完全不提供照明，而不是换成另一片天空。光线未命中场景时看到的始终是上方的天空辐亮度。</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <source>%1°</source>
        <translation type="vanished">%1°</translation>
    </message>
    <message>
        <source>No map — lighting from the built-in sky</source>
        <translation>未指定贴图 — 由内置天空照明</translation>
    </message>
    <message>
        <source>Preview only — not quantitative: an environment map and an analytic sun or sky are both lighting the scene, so the same illumination is counted twice. An HDRI sky already contains its own sun, and nothing aligns the two directions — expect two specular highlights in different places. Set sun and sky to 0 to light from the map alone, or turn the map off.</source>
        <translation>仅供预览 — 非定量结果：环境贴图与解析太阳／天空同时在照亮场景，同一份照明被重复计入。HDRI 天空本身就含有太阳，而两者的方向并不对齐 — 会在不同位置出现两个镜面高光。将太阳与天空设为 0 以仅用贴图照明，或关闭该贴图。</translation>
    </message>
    <message>
        <source>Choose Environment Map</source>
        <translation>选择环境贴图</translation>
    </message>
    <message>
        <source>Environment Maps (*.exr *.hdr *.png *.jpg *.jpeg);;All Files (*)</source>
        <translation>环境贴图 (*.exr *.hdr *.png *.jpg *.jpeg);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Virtual Ground</source>
        <translation>虚拟地面</translation>
    </message>
    <message>
        <source>Ground plane below the horizon</source>
        <translation>地平线以下的地面平面</translation>
    </message>
    <message>
        <source>A grey Lambert plane for rays that would otherwise see nothing below the horizon. It is lit by the sun, with shadows, and by the sky, and it reflects that light back onto the scene. Off, those rays see the sky model alone.</source>
        <translation>为本会在地平线以下什么也看不到的光线提供一个灰色朗伯平面。它由太阳（带阴影）和天空照亮，并把这些光反射回场景。关闭时，这些光线只会看到天空模型。</translation>
    </message>
    <message>
        <source>Height from the scene's lowest point</source>
        <translation>高度取自场景最低点</translation>
    </message>
    <message>
        <source>Height:</source>
        <translation>高度：</translation>
    </message>
    <message>
        <source>Height of the plane in world units, along the up axis.</source>
        <translation>平面高度，单位为世界单位，沿向上轴。</translation>
    </message>
    <message>
        <source>Albedo:</source>
        <translation>反照率：</translation>
    </message>
    <message>
        <source>Lambert reflectance in the reflective bands (VIS, NIR, SWIR) and RGB.</source>
        <translation>反射波段（VIS、NIR、SWIR）与 RGB 中的朗伯反射率。</translation>
    </message>
    <message>
        <source>Emissivity:</source>
        <translation>发射率：</translation>
    </message>
    <message>
        <source>Emissivity in the thermal bands (MWIR, LWIR).</source>
        <translation>热波段（MWIR、LWIR）中的发射率。</translation>
    </message>
    <message>
        <source>Ground temperature:</source>
        <translation>地表温度：</translation>
    </message>
    <message>
        <source>Scene default</source>
        <translation>场景默认值</translation>
    </message>
    <message>
        <source>Surface temperature of the plane in the thermal bands. 0 uses the scene's default temperature.</source>
        <translation>热波段中平面的表面温度。0 表示使用场景的默认温度。</translation>
    </message>
    <message>
        <source>Sky Distribution</source>
        <translation>天空分布</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>Isotropic</source>
        <translation>各向同性</translation>
    </message>
    <message>
        <source>Hosek-Wilkie</source>
        <translation>Hosek-Wilkie</translation>
    </message>
    <message>
        <source>Prague (2021)</source>
        <translation>Prague（2021）</translation>
    </message>
    <message>
        <source>The sky without the NN atmosphere. Isotropic spreads the sky&apos;s light evenly over the dome. Hosek-Wilkie gives the same horizontal irradiance the shape of a clear sky, in the visible bands. Prague (2021) is an atmosphere of its own, read from a dataset file: sky radiance, sun and view-path transmittance, in every band the dataset covers. With the NN atmosphere on, its own sky is used instead of any of them.</source>
        <translation>未启用 NN 大气时的天空。各向同性把天空光均匀地铺满天穹。Hosek-Wilkie 在可见光波段中保持水平辐照度不变，赋予它晴空的分布形状。Prague（2021）是一套独立的大气，从数据集文件读取天空辐亮度以及太阳与视线路径的透过率，适用于数据集覆盖的每个波段。启用 NN 大气时，改用其自带的天空，以上三者都不使用。</translation>
    </message>
    <message>
        <source>Prague Sky Model</source>
        <translation>Prague 天空模型</translation>
    </message>
    <message>
        <source>Dataset:</source>
        <translation>数据集：</translation>
    </message>
    <message>
        <source>Auto: search the default locations</source>
        <translation>自动：在默认位置查找</translation>
    </message>
    <message>
        <source>The Prague sky model&apos;s dataset file (.dat), downloaded from the model&apos;s GitHub page: PragueSkyModelGround.dat covers 320-760 nm, PragueSkyModelSWIR.dat 280-2480 nm. Empty searches QUANTILOOM_PRAGUE_DATASET, then the first PragueSkyModel*.dat under assets/sky_models.</source>
        <translation>Prague 天空模型的数据集文件（.dat），从该模型的 GitHub 页面下载：PragueSkyModelGround.dat 覆盖 320-760 nm，PragueSkyModelSWIR.dat 覆盖 280-2480 nm。留空时先查找 QUANTILOOM_PRAGUE_DATASET，再查找 assets/sky_models 下的第一个 PragueSkyModel*.dat。</translation>
    </message>
    <message>
        <source>Visibility:</source>
        <translation>能见度：</translation>
    </message>
    <message>
        <source>Ground-level meteorological range, 20 (hazy) to 131.8 km (very clear).</source>
        <translation>地面气象视距，20（有霾）到 131.8 km（非常晴朗）。</translation>
    </message>
    <message>
        <source>Observer altitude from the camera height</source>
        <translation>观测高度取自相机高度</translation>
    </message>
    <message>
        <source>Observer altitude:</source>
        <translation>观测高度：</translation>
    </message>
    <message>
        <source>Height of the observer above the ground, 0 to 15000 m. The model&apos;s sky and view-path attenuation are those seen from this altitude.</source>
        <translation>观测者离地高度，0 到 15000 m。模型给出的天空与视线路径衰减，都是从这一高度看到的。</translation>
    </message>
    <message>
        <source>Ground albedo from the virtual ground</source>
        <translation>地面反照率取自虚拟地面</translation>
    </message>
    <message>
        <source>The virtual ground&apos;s albedo when the ground is on, otherwise 0.15.</source>
        <translation>虚拟地面开启时取其反照率，否则为 0.15。</translation>
    </message>
    <message>
        <source>Ground albedo:</source>
        <translation>地面反照率：</translation>
    </message>
    <message>
        <source>Albedo of the ground the model&apos;s multiple scattering sees, 0 to 1.</source>
        <translation>模型的多次散射所见地面的反照率，0 到 1。</translation>
    </message>
    <message>
        <source>Needs a dataset from the Prague sky model&apos;s GitHub page; without one the sky stays isotropic. Applies to the visible bands with any dataset and to NIR and SWIR with the wide-range SWIR dataset; RGB, MWIR and LWIR keep the isotropic sky. With the NN atmosphere on, the NN sky is used instead.</source>
        <translation>需要从 Prague 天空模型的 GitHub 页面获取数据集；没有数据集时天空保持各向同性。任何数据集都作用于可见光波段，宽谱段的 SWIR 数据集还作用于 NIR 和 SWIR；RGB、MWIR 和 LWIR 保持各向同性天空。启用 NN 大气时，改用 NN 大气的天空。</translation>
    </message>
    <message>
        <source>Choose Prague Sky Dataset</source>
        <translation>选择 Prague 天空数据集</translation>
    </message>
    <message>
        <source>Prague Sky Model Datasets (*.dat);;All Files (*)</source>
        <translation>Prague 天空模型数据集 (*.dat);;所有文件 (*)</translation>
    </message>
    <message>
        <source>How the sky&apos;s light is spread over the dome without the NN atmosphere, in the visible bands. The horizontal sky irradiance is unchanged; only its distribution is. With the NN atmosphere on, its own sky is used instead.</source>
        <translation type="vanished">未启用 NN 大气时，在可见光波段中天空光在天穹上的分布方式。水平方向的天空辐照度不变，改变的只是它的分布。启用 NN 大气时，改用其自带的天空。</translation>
    </message>
    <message>
        <source>Turbidity:</source>
        <translation>浊度：</translation>
    </message>
    <message>
        <source>Haze of the Hosek-Wilkie sky, 1 (clear) to 10 (hazy).</source>
        <translation>Hosek-Wilkie 天空的雾霾程度，从 1（清澈）到 10（浑浊）。</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Render Se&amp;quence...</source>
        <translation>渲染序列(&amp;Q)...</translation>
    </message>
    <message>
        <source>Render this scene once per step of a temperature sweep</source>
        <translation>按温度扫描的每一步渲染一次该场景</translation>
    </message>
    <message>
        <source>Open a scene before rendering a sequence.</source>
        <translation>请先打开场景，再渲染序列。</translation>
    </message>
    <message>
        <source>(%1,%2) %3 K</source>
        <translation>(%1,%2) %3 K</translation>
    </message>
    <message>
        <source>&amp;File</source>
        <translation>文件(&amp;F)</translation>
    </message>
    <message>
        <source>E&amp;xit</source>
        <translation>退出(&amp;X)</translation>
    </message>
    <message>
        <source>&amp;Edit</source>
        <translation>编辑(&amp;E)</translation>
    </message>
    <message>
        <source>%1 is not a scene configuration: it names no scene.gltf, scene.usd or [[models]].</source>
        <translation>%1 不是场景配置：其中没有 scene.gltf、scene.usd 或 [[models]]。</translation>
    </message>
    <message>
        <source>Nothing selected to copy</source>
        <translation>没有选中可复制的物体</translation>
    </message>
    <message numerus="yes">
        <source>Copied %n object(s)</source>
        <translation>
            <numerusform>已复制 %n 个物体</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n object(s)</source>
        <translation>
            <numerusform>已粘贴 %n 个物体</numerusform>
        </translation>
    </message>
    <message>
        <source>Nothing to paste</source>
        <translation>剪贴板里没有可粘贴的物体</translation>
    </message>
    <message>
        <source>Clipboard objects no longer exist in this scene</source>
        <translation>剪贴板中的物体已不在当前场景中</translation>
    </message>
    <message>
        <source>Nothing selected to duplicate</source>
        <translation>没有选中可创建副本的物体</translation>
    </message>
    <message>
        <source>Nothing selected to delete</source>
        <translation>没有选中可删除的物体</translation>
    </message>
    <message>
        <source>Cannot delete every object in the scene</source>
        <translation>不能删除场景中的全部物体</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n object(s)</source>
        <translation>
            <numerusform>已删除 %n 个物体</numerusform>
        </translation>
    </message>
    <message>
        <source>Camera history reset: %1</source>
        <translation type="vanished">相机采集历史已重置：%1</translation>
    </message>
    <message>
        <source>ETA %1</source>
        <translation>剩余 %1</translation>
    </message>
    <message>
        <source>Render complete — %1 samples in %2</source>
        <translation>渲染完成 — %1 采样，用时 %2</translation>
    </message>
    <message>
        <source>Material %1 does not exist in this scene</source>
        <translation>此场景中不存在材质 %1</translation>
    </message>
    <message>
        <source>Select a material in the scene first</source>
        <translation>请先在场景中选择一个材质</translation>
    </message>
    <message>
        <source>Removed the measured spectrum from &apos;%1&apos;</source>
        <translation>已移除“%1”的实测光谱</translation>
    </message>
    <message>
        <source>Assign Failed</source>
        <translation>指派失败</translation>
    </message>
    <message>
        <source>The %1 spectral database was not found beside the application or in the working directory.</source>
        <translation>在应用程序目录和工作目录下都未找到 %1 光谱数据库。</translation>
    </message>
    <message>
        <source>Could not reconstruct &apos;%1&apos; in the %2 band:
%3</source>
        <translation>无法在 %2 波段重建 &apos;%1&apos;：
%3</translation>
    </message>
    <message>
        <source>Could not upload the spectrum for &apos;%1&apos;.</source>
        <translation>无法上传“%1”的光谱。</translation>
    </message>
    <message>
        <source>Bound the spectrum, but the surface renders flat: %1</source>
        <translation>光谱已绑定，但表面渲染为均一反射率：%1</translation>
    </message>
    <message>
        <source>Assigned %1 (%2, %3 band)</source>
        <translation>已指派 %1（%2，%3 波段）</translation>
    </message>
    <message numerus="yes">
        <source>Mixed %n endmember(s) on &apos;%1&apos; (%2, %3 band)</source>
        <translation>
            <numerusform>已在“%1”上混合 %n 个端元（%2，%3 波段）</numerusform>
        </translation>
    </message>
    <message>
        <source>Node %1</source>
        <translation>节点 %1</translation>
    </message>
    <message>
        <source>&apos;%1&apos; selected</source>
        <translation>已选中“%1”</translation>
    </message>
    <message numerus="yes">
        <source>%n object(s) selected</source>
        <translation>
            <numerusform>已选中 %n 个对象</numerusform>
        </translation>
    </message>
    <message>
        <source>&amp;Undo</source>
        <translation>撤销(&amp;U)</translation>
    </message>
    <message>
        <source>&amp;Undo %1</source>
        <translation>撤销 %1(&amp;U)</translation>
    </message>
    <message>
        <source>&amp;Redo</source>
        <translation>重做(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;View</source>
        <translation>视图(&amp;V)</translation>
    </message>
    <message>
        <source>&amp;Render</source>
        <translation>渲染(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;Start Render</source>
        <translation>开始渲染(&amp;S)</translation>
    </message>
    <message>
        <source>S&amp;top Render</source>
        <translation type="vanished">停止渲染(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Tools</source>
        <translation>工具(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Help</source>
        <translation>帮助(&amp;H)</translation>
    </message>
    <message>
        <source>&amp;About</source>
        <translation>关于(&amp;A)</translation>
    </message>
    <message>
        <source>About &amp;Qt</source>
        <translation>关于 Qt(&amp;Q)</translation>
    </message>
    <message>
        <source>Lighting</source>
        <translation>光照</translation>
    </message>
    <message>
        <source>Atmosphere</source>
        <translation>大气</translation>
    </message>
    <message>
        <source>Atmospheric preset: %1</source>
        <translation>大气预设：%1</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>就绪</translation>
    </message>
    <message>
        <source>Unsaved Changes</source>
        <translation>未保存的更改</translation>
    </message>
    <message>
        <source>Export failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <source>Debug mode: %1</source>
        <translation>调试模式：%1</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <source>EXR Image (*.exr);;PNG Image (*.png);;All Files (*)</source>
        <translation>EXR 图像 (*.exr);;PNG 图像 (*.png);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Camera reset</source>
        <translation>相机已重置</translation>
    </message>
    <message>
        <source>About Quantiloom</source>
        <translation>关于 Quantiloom</translation>
    </message>
    <message>
        <source>Samples: %1</source>
        <translation>采样数: %1</translation>
    </message>
    <message>
        <source>Material &apos;%1&apos; selected</source>
        <translation>已选中材质 &apos;%1&apos;</translation>
    </message>
    <message>
        <source>Material modified</source>
        <translation>材质已修改</translation>
    </message>
    <message>
        <source>Camera history reset</source>
        <translation>相机采集历史已重置</translation>
    </message>
    <message>
        <source>-- spp/s</source>
        <translation>-- spp/s</translation>
    </message>
    <message>
        <source>%1 spp/s</source>
        <translation>%1 spp/s</translation>
    </message>
    <message>
        <source>%1 ×%2</source>
        <translation>%1 ×%2</translation>
    </message>
    <message>
        <source>Samples accumulated per second of wall clock</source>
        <translation>每墙钟秒累积的采样数</translation>
    </message>
    <message>
        <source>Samples per second of wall clock. %1 frames/s, %2 ms per frame, %3 ms of it on the GPU</source>
        <translation>每墙钟秒累积的采样数。%1 帧/秒，每帧 %2 ms，其中 GPU %3 ms</translation>
    </message>
    <message>
        <source>Samples per second of wall clock. %1 frames/s, %2 ms per frame</source>
        <translation>每墙钟秒累积的采样数。%1 帧/秒，每帧 %2 ms</translation>
    </message>
    <message>
        <source>Tracing at %1x%2 while the view is moving.</source>
        <translation>视图移动期间按 %1x%2 追踪。</translation>
    </message>
    <message>
        <source>Lighting updated</source>
        <translation>光照已更新</translation>
    </message>
    <message>
        <source>Spectral mode: %1</source>
        <translation>光谱模式: %1</translation>
    </message>
    <message>
        <source>Vertex colours</source>
        <translation>顶点颜色</translation>
    </message>
    <message>
        <source>Vertex colours: %1</source>
        <translation>顶点颜色：%1</translation>
    </message>
    <message>
        <source>Target samples: infinite</source>
        <translation>目标采样数：无限</translation>
    </message>
    <message>
        <source>Target samples: %1</source>
        <translation>目标采样数：%1</translation>
    </message>
    <message>
        <source>Sky distribution: Prague (2021)</source>
        <translation>天空分布：Prague（2021）</translation>
    </message>
    <message>
        <source>default dataset</source>
        <translation>默认数据集</translation>
    </message>
    <message>
        <source>Prague sky: %1, visibility %2 km</source>
        <translation>Prague 天空：%1，能见度 %2 km</translation>
    </message>
    <message>
        <source>Prague sky</source>
        <translation>Prague 天空</translation>
    </message>
    <message>
        <source>Illuminant: RGB radiance only</source>
        <translation>光源：仅用 RGB 辐亮度</translation>
    </message>
    <message>
        <source>Illuminant Not Found</source>
        <translation>未找到光源文件</translation>
    </message>
    <message>
        <source>assets/luts/astmg173.csv was not found beside the application or in the working directory.</source>
        <translation>在应用程序目录和工作目录下都未找到 assets/luts/astmg173.csv。</translation>
    </message>
    <message>
        <source>Illuminant Failed</source>
        <translation>光源加载失败</translation>
    </message>
    <message>
        <source>Could not load the illuminant:
%1</source>
        <translation>无法加载光源：
%1</translation>
    </message>
    <message>
        <source>Illuminant loaded</source>
        <translation>光源已加载</translation>
    </message>
    <message>
        <source>Camera configuration failed: %1</source>
        <translation>相机配置失败：%1</translation>
    </message>
    <message>
        <source>The thermal solve is off.</source>
        <translation>热求解已关闭。</translation>
    </message>
    <message>
        <source>Camera history will reset on the next frame</source>
        <translation>相机采集历史将在下一帧重置</translation>
    </message>
    <message>
        <source>Timeline</source>
        <translation>时间轴</translation>
    </message>
    <message>
        <source>Display enhancement off</source>
        <translation>已关闭显示增强</translation>
    </message>
    <message>
        <source>linear</source>
        <translation>线性</translation>
    </message>
    <message>
        <source>equalized</source>
        <translation>均衡</translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation>CLAHE</translation>
    </message>
    <message>
        <source>greyscale</source>
        <translation>灰度</translation>
    </message>
    <message>
        <source>inverted</source>
        <translation>反相</translation>
    </message>
    <message>
        <source>ironbow</source>
        <translation>铁红</translation>
    </message>
    <message>
        <source>rainbow</source>
        <translation>彩虹</translation>
    </message>
    <message>
        <source>viridis</source>
        <translation>viridis</translation>
    </message>
    <message>
        <source>Display enhancement on (%1, %2, %3–%4%)</source>
        <translation>显示增强已开启（%1，%2，%3–%4%）</translation>
    </message>
    <message>
        <source>Emission spectrum</source>
        <translation>发射光谱</translation>
    </message>
    <message>
        <source>Could not bind &apos;%1&apos;:

%2</source>
        <translation>无法绑定“%1”：

%2</translation>
    </message>
    <message>
        <source>MCP server stopped</source>
        <translation>MCP 服务已停止</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 服务</translation>
    </message>
    <message>
        <source>Could not start the MCP server.

%1</source>
        <translation>无法启动 MCP 服务。

%1</translation>
    </message>
    <message>
        <source>MCP server on 127.0.0.1:%1</source>
        <translation>MCP 服务运行于 127.0.0.1:%1</translation>
    </message>
    <message>
        <source>MCP :%1</source>
        <translation>MCP :%1</translation>
    </message>
    <message>
        <source>Camera trajectory</source>
        <translation>相机轨迹</translation>
    </message>
    <message>
        <source>Camera keyframe</source>
        <translation>相机关键帧</translation>
    </message>
    <message>
        <source>Spectral mode</source>
        <translation>光谱模式</translation>
    </message>
    <message>
        <source>Wavelength</source>
        <translation>波长</translation>
    </message>
    <message>
        <source>Camera simulation</source>
        <translation>相机模拟</translation>
    </message>
    <message>
        <source>Could not read the current frame.</source>
        <translation>无法读取当前帧。</translation>
    </message>
    <message>
        <source>Thermal time</source>
        <translation>热求解时间</translation>
    </message>
    <message>
        <source>Target samples</source>
        <translation>目标采样数</translation>
    </message>
    <message>
        <source>Atmosphere Not Applied</source>
        <translation type="vanished">未应用大气设置</translation>
    </message>
    <message>
        <source>This atmosphere cannot be paired with the scene&apos;s sun:

%1</source>
        <translation type="vanished">该大气无法与场景的太阳光谱搭配：

%1</translation>
    </message>
    <message>
        <source>Will export an EXR when the target is reached</source>
        <translation>达到目标采样数时将导出 EXR</translation>
    </message>
    <message>
        <source>Automatic export off</source>
        <translation>已关闭自动导出</translation>
    </message>
    <message>
        <source>The stored MCP port (%1) is not a port number from 1 to 65535. Start Studio with --mcp=PORT to set it.</source>
        <translation>已保存的 MCP 端口（%1）不是 1 到 65535 之间的端口号。请以 --mcp=PORT 启动 Studio 来设置。</translation>
    </message>
    <message>
        <source>Field of view</source>
        <translation>视场角</translation>
    </message>
    <message>
        <source>Hyperspectral cube range</source>
        <translation>高光谱立方体范围</translation>
    </message>
    <message>
        <source>Thermal parameters</source>
        <translation>热求解参数</translation>
    </message>
    <message>
        <source>Workspace: %1</source>
        <translation>工作区：%1</translation>
    </message>
    <message>
        <source>The renderer failed to start</source>
        <translation>渲染器启动失败</translation>
    </message>
    <message>
        <source>Renderer Unavailable</source>
        <translation>渲染器不可用</translation>
    </message>
    <message>
        <source>Building thermal epoch %1 of %2…</source>
        <translation>正在构建热学几何分段 %1 / %2…</translation>
    </message>
    <message>
        <source>Local space</source>
        <translation>局部坐标系</translation>
    </message>
    <message>
        <source>World space</source>
        <translation>世界坐标系</translation>
    </message>
    <message>
        <source>&amp;Open...</source>
        <translation>打开(&amp;O)...</translation>
    </message>
    <message>
        <source>Open &amp;Recent</source>
        <translation>打开最近使用的场景(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;Save</source>
        <translation>保存(&amp;S)</translation>
    </message>
    <message>
        <source>Save &amp;As...</source>
        <translation>另存为(&amp;A)...</translation>
    </message>
    <message>
        <source>Export &amp;Image (raw render)...</source>
        <translation>导出图像（原始渲染结果）(&amp;I)...</translation>
    </message>
    <message>
        <source>Export Fusion Dataset...</source>
        <translation>导出融合数据集...</translation>
    </message>
    <message>
        <source>Render Hyperspectral &amp;Cube...</source>
        <translation>渲染高光谱立方体(&amp;C)……</translation>
    </message>
    <message>
        <source>Trace every band to completion and stream the cube to disk</source>
        <translation>把每个波段渲染到收敛并将立方体流式写入磁盘</translation>
    </message>
    <message>
        <source>Export Thermal &amp;Elements (CSV)...</source>
        <translation>导出热元素表(&amp;E)...</translation>
    </message>
    <message>
        <source>Write the solved temperature per triangle at the hour on screen, with the material properties the solve actually used.</source>
        <translation>把屏幕上那一时刻每个三角面解出的温度写出来，并附上求解实际使用的材质物性。</translation>
    </message>
    <message>
        <source>Write the accumulated render without display mapping.</source>
        <translation>写出累积得到的渲染结果，不含显示映射。</translation>
    </message>
    <message>
        <source>Save Screensho&amp;t (as displayed)</source>
        <translation>保存截图（所见即所得）(&amp;T)</translation>
    </message>
    <message>
        <source>Write what the viewport shows, display mapping included.</source>
        <translation>写出视口当前显示的画面，含显示映射。</translation>
    </message>
    <message>
        <source>&amp;Transform</source>
        <translation>变换(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Translate</source>
        <translation>移动(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Rotate</source>
        <translation>旋转(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;Scale</source>
        <translation>缩放(&amp;S)</translation>
    </message>
    <message>
        <source>&amp;Local Space</source>
        <translation>局部坐标系(&amp;L)</translation>
    </message>
    <message>
        <source>Transform along the object&apos;s own axes instead of the world&apos;s</source>
        <translation>沿物体自身的坐标轴变换，而非世界坐标轴</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>全选(&amp;A)</translation>
    </message>
    <message>
        <source>&amp;Invert Selection</source>
        <translation>反选(&amp;I)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <translation>复制(&amp;C)</translation>
    </message>
    <message>
        <source>&amp;Paste</source>
        <translation>粘贴(&amp;P)</translation>
    </message>
    <message>
        <source>Paste as instances: geometry and materials stay shared with the source.</source>
        <translation>以实例方式粘贴：几何体与材质与源物体保持共享。</translation>
    </message>
    <message>
        <source>D&amp;uplicate</source>
        <translation>创建副本(&amp;U)</translation>
    </message>
    <message>
        <source>De&amp;lete</source>
        <translation>删除(&amp;L)</translation>
    </message>
    <message>
        <source>&amp;Preferences...</source>
        <translation>首选项(&amp;P)...</translation>
    </message>
    <message>
        <source>&amp;Workspace</source>
        <translation>工作区(&amp;W)</translation>
    </message>
    <message>
        <source>&amp;Panels</source>
        <translation>面板(&amp;P)</translation>
    </message>
    <message>
        <source>&amp;Reset Layout</source>
        <translation>重置布局(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;Theme</source>
        <translation>主题(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Camera</source>
        <translation>相机(&amp;C)</translation>
    </message>
    <message>
        <source>&amp;Reset View</source>
        <translation>重置视角(&amp;R)</translation>
    </message>
    <message>
        <source>&amp;Frame Selected</source>
        <translation>聚焦选中(&amp;F)</translation>
    </message>
    <message>
        <source>Orbit around the selection and pull back to fit it</source>
        <translation>以选中对象为轴心，并拉远至完整可见</translation>
    </message>
    <message>
        <source>Frame &amp;All</source>
        <translation>聚焦全部(&amp;A)</translation>
    </message>
    <message>
        <source>&amp;Orthographic</source>
        <translation>正交投影(&amp;O)</translation>
    </message>
    <message>
        <source>Parallel projection: edges stay parallel and two things the same size measure the same at any depth</source>
        <translation>平行投影：边保持平行，同样大小的物体在任何深度上量出来都一样</translation>
    </message>
    <message>
        <source>&amp;Front</source>
        <translation>前视图(&amp;F)</translation>
    </message>
    <message>
        <source>&amp;Back</source>
        <translation>后视图(&amp;B)</translation>
    </message>
    <message>
        <source>Ri&amp;ght</source>
        <translation>右视图(&amp;G)</translation>
    </message>
    <message>
        <source>&amp;Left</source>
        <translation>左视图(&amp;L)</translation>
    </message>
    <message>
        <source>&amp;Top</source>
        <translation>顶视图(&amp;T)</translation>
    </message>
    <message>
        <source>Botto&amp;m</source>
        <translation>底视图(&amp;M)</translation>
    </message>
    <message>
        <source>&amp;Debug Visualization</source>
        <translation>调试可视化(&amp;D)</translation>
    </message>
    <message>
        <source>Display &amp;Enhancement (CLAHE)</source>
        <translation type="vanished">显示增强（CLAHE）(&amp;E)</translation>
    </message>
    <message>
        <source>Affects the viewport and screenshots only; exported images keep their raw values.</source>
        <translation>只影响视口与截图；导出的图像保留原始数值。</translation>
    </message>
    <message>
        <source>Show &amp;Grid</source>
        <translation>显示网格(&amp;G)</translation>
    </message>
    <message>
        <source>Ground grid overlay in the viewport; does not affect renders or accumulation.</source>
        <translation>在视口中叠加地面网格；不影响渲染结果与累积。</translation>
    </message>
    <message>
        <source>&amp;Adaptive Resolution During Motion</source>
        <translation>运动时自适应分辨率(&amp;A)</translation>
    </message>
    <message>
        <source>Trace fewer pixels while the camera or a gizmo is being dragged, for a smoother viewport. The image sharpens again when the gesture ends; exported images are never affected.</source>
        <translation>拖动相机或变换手柄时减少追踪的像素数，让视口更流畅。手势结束后图像重新变清晰；导出图像始终不受影响。</translation>
    </message>
    <message>
        <source>Discard the accumulated samples and render from scratch</source>
        <translation>丢弃已累积的采样，从头开始渲染</translation>
    </message>
    <message>
        <source>&amp;Resume Render</source>
        <translation>继续渲染(&amp;R)</translation>
    </message>
    <message>
        <source>Carry on from the samples already accumulated</source>
        <translation>从已累积的采样继续</translation>
    </message>
    <message>
        <source>Reset &amp;Accumulation</source>
        <translation>重置累积(&amp;A)</translation>
    </message>
    <message>
        <source>&amp;Quality</source>
        <translation>质量(&amp;Q)</translation>
    </message>
    <message>
        <source>&amp;Spectral Mode</source>
        <translation>光谱模式(&amp;S)</translation>
    </message>
    <message>
        <source>&amp;Timeline</source>
        <translation type="vanished">时间轴(&amp;T)</translation>
    </message>
    <message>
        <source>Create Default Timeline</source>
        <translation>创建默认时间轴</translation>
    </message>
    <message>
        <source>Capture Camera Keyframe</source>
        <translation>捕获相机关键帧</translation>
    </message>
    <message>
        <source>Add Camera Keyframe</source>
        <translation>添加相机关键帧</translation>
    </message>
    <message>
        <source>Update Camera Keyframe</source>
        <translation>更新相机关键帧</translation>
    </message>
    <message>
        <source>Delete Camera Keyframe</source>
        <translation>删除相机关键帧</translation>
    </message>
    <message>
        <source>&amp;Play / Pause</source>
        <translation>播放/暂停(&amp;P)</translation>
    </message>
    <message>
        <source>Run the clock. Which of the two playback modes it uses is the panel&apos;s Mode setting.</source>
        <translation>让时钟走起来。用两种播放方式中的哪一种，由面板上的「模式」决定。</translation>
    </message>
    <message>
        <source>Pre&amp;vious Tick</source>
        <translation>上一时间刻(&amp;V)</translation>
    </message>
    <message>
        <source>&amp;Next Tick</source>
        <translation>下一时间刻(&amp;N)</translation>
    </message>
    <message>
        <source>Go to &amp;Start</source>
        <translation>回到起点(&amp;S)</translation>
    </message>
    <message>
        <source>Go to &amp;End</source>
        <translation>跳到终点(&amp;E)</translation>
    </message>
    <message>
        <source>&amp;Loop</source>
        <translation>循环(&amp;L)</translation>
    </message>
    <message>
        <source>Main Toolbar</source>
        <translation>主工具栏</translation>
    </message>
    <message>
        <source> Spectral: </source>
        <translation type="vanished"> 光谱：</translation>
    </message>
    <message>
        <source> Debug: </source>
        <translation type="vanished"> 调试：</translation>
    </message>
    <message>
        <source>&amp;Assign Measured Spectrum</source>
        <translation>指派实测光谱(&amp;A)</translation>
    </message>
    <message>
        <source>Bind the material selected in the scene to the spectrum highlighted in the Spectral Library, replacing anything already bound</source>
        <translation>把场景中选中的材质绑定到光谱库里高亮的那条光谱，并替换已绑定的全部端元</translation>
    </message>
    <message>
        <source>Add Spectral &amp;Endmember</source>
        <translation>添加光谱端元(&amp;E)</translation>
    </message>
    <message>
        <source>Add the highlighted spectrum alongside the ones already bound, so the surface renders as a mixture of measured materials</source>
        <translation>在已绑定的光谱之外再加上高亮的这条，使表面渲染为多种实测材质的混合</translation>
    </message>
    <message>
        <source>&amp;Prague (2021)</source>
        <translation>Prague（2021）(&amp;P)</translation>
    </message>
    <message>
        <source>The Prague sky model: sky radiance and sun and view-path transmittance from a dataset file. With the NN atmosphere on, the NN sky is used instead</source>
        <translation>Prague 天空模型：从数据集文件读取天空辐亮度以及太阳与视线路径的透过率。启用 NN 大气时，改用 NN 大气的天空</translation>
    </message>
    <message>
        <source>Prague Sky &amp;Dataset...</source>
        <translation>Prague 天空数据集(&amp;D)……</translation>
    </message>
    <message>
        <source>Choose the Prague sky model&apos;s dataset file (.dat), downloaded from the model&apos;s GitHub page</source>
        <translation>选择 Prague 天空模型的数据集文件（.dat），可从该模型的 GitHub 页面下载</translation>
    </message>
    <message>
        <source>Spectral Material &amp;Generator</source>
        <translation>光谱材质生成器(&amp;G)</translation>
    </message>
    <message>
        <source>&amp;MCP Server</source>
        <translation>MCP 服务(&amp;M)</translation>
    </message>
    <message>
        <source>Let an agent drive Studio over a local connection</source>
        <translation>让 Agent 通过本机连接操作 Studio</translation>
    </message>
    <message>
        <source>&amp;Keyboard Shortcuts</source>
        <translation>快捷键参考(&amp;K)</translation>
    </message>
    <message>
        <source>Reading &amp;Debug Output</source>
        <translation>调试输出判读(&amp;D)</translation>
    </message>
    <message>
        <source>Hover the viewport to inspect</source>
        <translation>把光标悬停在视口上以查看数值</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>未命名</translation>
    </message>
    <message>
        <source>%1[*] — Quantiloom Studio</source>
        <translation>%1[*] — Quantiloom Studio</translation>
    </message>
    <message>
        <source>The scene configuration has been modified. Save your changes?</source>
        <translation>场景配置已修改，是否保存？</translation>
    </message>
    <message>
        <source>Open Failed</source>
        <translation>打开失败</translation>
    </message>
    <message>
        <source>This file no longer exists:
%1</source>
        <translation type="vanished">该文件已不存在：
%1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>（无）</translation>
    </message>
    <message>
        <source>Clear List</source>
        <translation>清空列表</translation>
    </message>
    <message>
        <source>Open Scene or Configuration</source>
        <translation>打开场景或配置</translation>
    </message>
    <message>
        <source>Scenes and Configurations (*.toml *.gltf *.glb *.usd *.usda *.usdc *.usdz);;TOML Configuration (*.toml);;glTF Files (*.gltf *.glb);;OpenUSD Files (*.usd *.usda *.usdc *.usdz);;All Files (*)</source>
        <translation>场景与配置文件 (*.toml *.gltf *.glb *.usd *.usda *.usdc *.usdz);;TOML 配置 (*.toml);;glTF 文件 (*.gltf *.glb);;OpenUSD 文件 (*.usd *.usda *.usdc *.usdz);;所有文件 (*)</translation>
    </message>
    <message>
        <source>No such file: %1</source>
        <translation>找不到文件：%1</translation>
    </message>
    <message>
        <source>Failed to load configuration: %1</source>
        <translation>加载配置失败：%1</translation>
    </message>
    <message>
        <source>%1 is not a scene configuration: it names no scene.gltf or scene.usd.</source>
        <translation type="vanished">%1 不是场景配置：其中没有指定 scene.gltf 或 scene.usd。</translation>
    </message>
    <message>
        <source>Loaded configuration: %1</source>
        <translation type="vanished">已加载配置：%1</translation>
    </message>
    <message>
        <source>Loading %1...</source>
        <translation>正在加载 %1...</translation>
    </message>
    <message>
        <source>Save Configuration As</source>
        <translation>配置另存为</translation>
    </message>
    <message>
        <source>TOML Configuration (*.toml)</source>
        <translation>TOML 配置 (*.toml)</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>Failed to write configuration: %1</source>
        <translation>写入配置失败：%1</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation>已保存 %1</translation>
    </message>
    <message>
        <source>No Scene</source>
        <translation>没有场景</translation>
    </message>
    <message>
        <source>Open a scene before rendering a cube.</source>
        <translation>请先打开场景再渲染立方体。</translation>
    </message>
    <message>
        <source>No Thermal Solve</source>
        <translation>未启用热求解</translation>
    </message>
    <message>
        <source>Turn the thermal solve on before exporting its elements: this writes the field the solver produced, and without a solve there is none. A scene whose temperatures were typed rather than solved is already in the configuration.</source>
        <translation>导出元素表前请先启用热求解：它写出的是求解器产生的温度场，没有求解就没有这个场。若场景的温度是直接指定而非解出的，那些数值已经在配置文件里了。</translation>
    </message>
    <message>
        <source>Export Thermal Elements</source>
        <translation>导出热元素表</translation>
    </message>
    <message>
        <source>CSV files (*.csv);;All files (*)</source>
        <translation>CSV 文件 (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Could not write the thermal elements:

%1</source>
        <translation>无法写入热元素表：

%1</translation>
    </message>
    <message>
        <source>Wrote the thermal elements at %1 h to %2</source>
        <translation>已写出 %1 h 处的热元素表到 %2</translation>
    </message>
    <message>
        <source>Export Image (raw render)</source>
        <translation>导出图像（原始渲染结果）</translation>
    </message>
    <message>
        <source>Failed to capture the image. Make sure a scene is loaded.</source>
        <translation>抓取图像失败，请确认已加载场景。</translation>
    </message>
    <message>
        <source>Exported %1</source>
        <translation>已导出 %1</translation>
    </message>
    <message>
        <source>Failed to save the image:
%1</source>
        <translation>保存图像失败：
%1</translation>
    </message>
    <message>
        <source>Open a scene before exporting a fusion dataset.</source>
        <translation>请先打开场景，再导出融合数据集。</translation>
    </message>
    <message>
        <source>Rendering stopped</source>
        <translation>渲染已停止</translation>
    </message>
    <message>
        <source>Rendering Stopped</source>
        <translation>渲染已停止</translation>
    </message>
    <message>
        <source>Recording a frame failed, so the viewport has stopped rendering this scene. The log has the reason. Reopen the scene to render it again.</source>
        <translation>录制一帧时失败，视口已停止渲染此场景，原因见日志。重新打开场景即可恢复渲染。</translation>
    </message>
    <message>
        <source>Display &amp;Enhancement</source>
        <translation>显示增强(&amp;E)</translation>
    </message>
    <message>
        <source>&amp;Pause Render</source>
        <translation>暂停渲染(&amp;P)</translation>
    </message>
    <message>
        <source>Stop tracing, keeping the samples so far</source>
        <translation>停止追踪，保留已累积的采样</translation>
    </message>
    <message>
        <source>&amp;Vertex Colours</source>
        <translation>顶点颜色(&amp;V)</translation>
    </message>
    <message>
        <source>Ti&amp;meline</source>
        <translation>时间轴(&amp;M)</translation>
    </message>
    <message>
        <source>Key the viewport&apos;s camera at the clock&apos;s time; with a key selected, replace it</source>
        <translation>在当前时钟时刻以视口相机记录关键帧；若已选中关键帧则替换它</translation>
    </message>
    <message>
        <source>Spectral:</source>
        <translation>光谱：</translation>
    </message>
    <message>
        <source>Debug:</source>
        <translation>调试：</translation>
    </message>
    <message>
        <source>Other mode</source>
        <translation>其他模式</translation>
    </message>
    <message>
        <source>&amp;Remove Spectral Endmember</source>
        <translation>移除光谱端元(&amp;R)</translation>
    </message>
    <message>
        <source>Drop the endmember selected in the Spectral Library&apos;s list</source>
        <translation>移除光谱库列表中选中的端元</translation>
    </message>
    <message>
        <source>&amp;Lighting</source>
        <translation>光照(&amp;L)</translation>
    </message>
    <message>
        <source>Choose &amp;Environment Map...</source>
        <translation>选择环境贴图(&amp;E)……</translation>
    </message>
    <message>
        <source>&amp;Light from Environment Map</source>
        <translation>使用环境贴图照明(&amp;L)</translation>
    </message>
    <message>
        <source>&amp;Clear Environment Map</source>
        <translation>清除环境贴图(&amp;C)</translation>
    </message>
    <message>
        <source>&amp;Illuminant</source>
        <translation>光源(&amp;I)</translation>
    </message>
    <message>
        <source>None — RGB radiance only</source>
        <translation type="vanished">无 — 仅用 RGB 辐亮度</translation>
    </message>
    <message>
        <source>Equal energy (CIE E)</source>
        <translation type="vanished">等能光源（CIE E）</translation>
    </message>
    <message>
        <source>ASTM G-173 (bundled)</source>
        <translation type="vanished">ASTM G-173（内置）</translation>
    </message>
    <message>
        <source>From file...</source>
        <translation type="vanished">从文件选择……</translation>
    </message>
    <message>
        <source>&amp;Camera Simulation</source>
        <translation>相机模拟(&amp;C)</translation>
    </message>
    <message>
        <source>Render through the physical camera on the Camera panel</source>
        <translation>通过相机面板上的物理相机进行渲染</translation>
    </message>
    <message>
        <source>&amp;Thermal Solve</source>
        <translation>热求解(&amp;T)</translation>
    </message>
    <message>
        <source>Solve surface temperatures over the simulated day</source>
        <translation>求解模拟日内的地表温度</translation>
    </message>
    <message>
        <source>E&amp;xport EXR When Target Is Reached</source>
        <translation>达到目标时导出 EXR(&amp;X)</translation>
    </message>
    <message>
        <source>Writes beside the open configuration, named after it and the sample count. Has no effect in Infinite mode, which has no target to reach.</source>
        <translation>写入到已打开配置的同目录，以配置名和采样数命名。无限模式没有目标采样数，此项不生效。</translation>
    </message>
    <message>
        <source>Load Comparison &amp;Reference...</source>
        <translation>载入比对参考图(&amp;R)……</translation>
    </message>
    <message>
        <source>&amp;Compare with Current Frame</source>
        <translation>与当前帧比对(&amp;C)</translation>
    </message>
    <message>
        <source>Bias, RMSE, 95th percentile and worst pixel of the frame on screen against the reference, in the Comparison panel</source>
        <translation>在比对面板中给出屏幕当前帧相对参考图的偏差、RMSE、第 95 百分位与最差像素</translation>
    </message>
    <message>
        <source>This file no longer exists:
%1

Remove it from the recent files?</source>
        <translation>该文件已不存在：
%1

要从最近文件中移除吗？</translation>
    </message>
    <message>
        <source>Render in Progress</source>
        <translation>渲染进行中</translation>
    </message>
    <message>
        <source>An offline render is still running. Stop it, or wait for it to finish, before closing Quantiloom Studio.</source>
        <translation>离线渲染仍在运行。请先停止它或等待完成，再关闭 Quantiloom Studio。</translation>
    </message>
    <message>
        <source>Still opening %1 — try again when it has loaded</source>
        <translation>仍在打开 %1 — 请在加载完成后再试</translation>
    </message>
    <message>
        <source>Fusion Export</source>
        <translation>融合导出</translation>
    </message>
    <message>
        <source>Camera</source>
        <translation>相机</translation>
    </message>
    <message>
        <source>Could not restore the viewport camera: %1</source>
        <translation>无法恢复视口相机：%1</translation>
    </message>
    <message>
        <source>Open a scene before exporting camera products.</source>
        <translation>请先打开场景，再导出相机产品。</translation>
    </message>
    <message>
        <source>EXR Image (*.exr);;All Files (*)</source>
        <translation>EXR 图像 (*.exr);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Could not restore the camera product request: %1</source>
        <translation>无法恢复相机产品请求：%1</translation>
    </message>
    <message numerus="yes">
        <source>Exported %n camera product(s) to %1</source>
        <translation>
            <numerusform>已将 %n 个相机产品导出到 %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Open a scene before exporting an image.</source>
        <translation>请先打开场景再导出图像。</translation>
    </message>
    <message>
        <source>Rendering (infinite)</source>
        <translation>正在渲染（无限）</translation>
    </message>
    <message>
        <source>Rendering from scratch to %1 samples</source>
        <translation>正在从头渲染，目标 %1 个采样</translation>
    </message>
    <message>
        <source>Resuming from %1 samples (infinite)</source>
        <translation>从 %1 采样继续（无限）</translation>
    </message>
    <message>
        <source>Resuming from %1 samples to %2</source>
        <translation>从 %1 采样继续至 %2</translation>
    </message>
    <message>
        <source>Rendering stopped at %1 samples</source>
        <translation>渲染已在第 %1 个采样处停止</translation>
    </message>
    <message>
        <source>Render complete, but the image could not be captured</source>
        <translation>渲染完成，但无法捕获图像</translation>
    </message>
    <message>
        <source>Render complete, but %1 could not be created</source>
        <translation>渲染完成，但无法创建 %1</translation>
    </message>
    <message>
        <source>Render complete — %1 samples, exported to %2</source>
        <translation>渲染完成 — %1 采样，已导出至 %2</translation>
    </message>
    <message>
        <source>Render complete, but the export to %1 failed</source>
        <translation>渲染完成，但导出至 %1 失败</translation>
    </message>
    <message>
        <source>Orthographic projection</source>
        <translation>正交投影</translation>
    </message>
    <message>
        <source>Perspective projection</source>
        <translation>透视投影</translation>
    </message>
    <message numerus="yes">
        <source>Framed %n object(s)</source>
        <translation>
            <numerusform>已聚焦 %n 个对象</numerusform>
        </translation>
    </message>
    <message>
        <source>Framed the scene</source>
        <translation>已聚焦整个场景</translation>
    </message>
    <message>
        <source>Layout reset for %1</source>
        <translation>已重置“%1”工作区的布局</translation>
    </message>
    <message>
        <source>Failed to capture the screenshot. Make sure a scene is loaded.</source>
        <translation>抓取截图失败，请确认已加载场景。</translation>
    </message>
    <message>
        <source>Failed to create the screenshot directory:
%1</source>
        <translation>创建截图目录失败：
%1</translation>
    </message>
    <message>
        <source>Failed to save the EXR file:
%1</source>
        <translation>保存 EXR 文件失败：
%1</translation>
    </message>
    <message>
        <source>The EXR was saved but the PNG failed:
%1</source>
        <translation>EXR 已保存，但 PNG 保存失败：
%1</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Quantiloom&lt;/h3&gt;&lt;p&gt;Version %1&lt;/p&gt;&lt;p&gt;A spectral renderer with hardware ray tracing support.&lt;/p&gt;&lt;p&gt;Features:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;Hardware ray tracing&lt;/li&gt;&lt;li&gt;Spectral rendering&lt;/li&gt;&lt;li&gt;PBR materials with spectral extensions&lt;/li&gt;&lt;li&gt;Atmospheric scattering&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Copyright (c) 2025-2026 blitzcolo&lt;/p&gt;</source>
        <translation>&lt;h3&gt;Quantiloom&lt;/h3&gt;&lt;p&gt;版本 %1&lt;/p&gt;&lt;p&gt;支持硬件光线追踪的光谱渲染器。&lt;/p&gt;&lt;p&gt;功能特性：&lt;/p&gt;&lt;ul&gt;&lt;li&gt;硬件光线追踪&lt;/li&gt;&lt;li&gt;光谱渲染&lt;/li&gt;&lt;li&gt;支持光谱扩展的PBR材质&lt;/li&gt;&lt;li&gt;大气散射&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;版权所有 (c) 2025-2026 blitzcolo&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Right-drag</source>
        <translation>右键拖动</translation>
    </message>
    <message>
        <source>Orbit the camera</source>
        <translation>环绕相机</translation>
    </message>
    <message>
        <source>Middle-drag</source>
        <translation>中键拖动</translation>
    </message>
    <message>
        <source>Pan the camera</source>
        <translation>平移相机</translation>
    </message>
    <message>
        <source>Wheel</source>
        <translation>滚轮</translation>
    </message>
    <message>
        <source>Zoom</source>
        <translation>缩放视距</translation>
    </message>
    <message>
        <source>W / A / S / D</source>
        <translation>W / A / S / D</translation>
    </message>
    <message>
        <source>Fly the camera</source>
        <translation>自由飞行</translation>
    </message>
    <message>
        <source>Q / E</source>
        <translation>Q / E</translation>
    </message>
    <message>
        <source>Move the camera down / up</source>
        <translation>相机下降／上升</translation>
    </message>
    <message>
        <source>Shift</source>
        <translation>Shift</translation>
    </message>
    <message>
        <source>Fine control while dragging</source>
        <translation>拖动时进行精细调整</translation>
    </message>
    <message>
        <source>G</source>
        <translation>G</translation>
    </message>
    <message>
        <source>Translate mode</source>
        <translation>移动模式</translation>
    </message>
    <message>
        <source>R</source>
        <translation>R</translation>
    </message>
    <message>
        <source>Rotate mode</source>
        <translation>旋转模式</translation>
    </message>
    <message>
        <source>T</source>
        <translation>T</translation>
    </message>
    <message>
        <source>Scale mode</source>
        <translation>缩放模式</translation>
    </message>
    <message>
        <source>X / Y / Z</source>
        <translation type="vanished">X / Y / Z</translation>
    </message>
    <message>
        <source>Constrain the transform to an axis</source>
        <translation type="vanished">把变换约束到某一坐标轴</translation>
    </message>
    <message>
        <source>Space</source>
        <translation>Space</translation>
    </message>
    <message>
        <source>Toggle world / local space</source>
        <translation>切换世界／局部坐标系</translation>
    </message>
    <message>
        <source>Escape</source>
        <translation>Esc</translation>
    </message>
    <message>
        <source>Cancel the drag, then clear the selection</source>
        <translation>取消拖动，再清除选择</translation>
    </message>
    <message>
        <source>Left-drag</source>
        <translation>左键拖动</translation>
    </message>
    <message>
        <source>Transform the selection</source>
        <translation>变换所选对象</translation>
    </message>
    <message>
        <source>Hover</source>
        <translation>悬停</translation>
    </message>
    <message>
        <source>Read the pixel under the cursor in debug modes</source>
        <translation>在调试模式下读取光标处的像素值</translation>
    </message>
    <message>
        <source>Preferences saved</source>
        <translation>首选项已保存</translation>
    </message>
    <message>
        <source>Failed to load environment map: %1</source>
        <translation>环境贴图加载失败：%1</translation>
    </message>
    <message>
        <source>Environment map cleared</source>
        <translation>已清除环境贴图</translation>
    </message>
    <message>
        <source>Lighting from %1</source>
        <translation>正在使用 %1 照明</translation>
    </message>
    <message>
        <source>Environment map off — it contributes no light</source>
        <translation>环境贴图已关闭 — 不提供任何照明</translation>
    </message>
    <message>
        <source>Wavelength: %1 nm</source>
        <translation>波长: %1 nm</translation>
    </message>
    <message>
        <source>Accumulation reset</source>
        <translation>累积已重置</translation>
    </message>
    <message>
        <source>&amp;Redo %1</source>
        <translation>重做 %1(&amp;R)</translation>
    </message>
    <message>
        <source>Select a debug mode to inspect pixels</source>
        <translation>先选择一种调试模式才能查看像素值</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>(%1,%2) %3</source>
        <translation>(%1,%2) %3</translation>
    </message>
    <message>
        <source>(%1,%2) read failed</source>
        <translation>(%1,%2) 读取失败</translation>
    </message>
    <message>
        <source>Scene Load Failed</source>
        <translation>场景加载失败</translation>
    </message>
    <message>
        <source>Failed to load scene</source>
        <translation>场景加载失败</translation>
    </message>
    <message>
        <source>%1 objects selected</source>
        <translation type="vanished">已选中 %1 个对象</translation>
    </message>
    <message>
        <source>[G] Translate</source>
        <translation>[G] 移动</translation>
    </message>
    <message>
        <source>[R] Rotate</source>
        <translation>[R] 旋转</translation>
    </message>
    <message>
        <source>[T] Scale</source>
        <translation>[T] 缩放</translation>
    </message>
    <message>
        <source>Screenshot Failed</source>
        <translation>截图失败</translation>
    </message>
    <message>
        <source>Screenshot failed</source>
        <translation>截图失败</translation>
    </message>
    <message>
        <source>Screenshot failed (EXR)</source>
        <translation>截图失败 (EXR)</translation>
    </message>
    <message>
        <source>Screenshot Warning</source>
        <translation>截图警告</translation>
    </message>
    <message>
        <source>Screenshot saved (EXR only): %1</source>
        <translation>截图已保存（仅 EXR）：%1</translation>
    </message>
    <message>
        <source>Screenshot saved: %1.{exr,png}</source>
        <translation>截图已保存：%1.{exr,png}</translation>
    </message>
    <message>
        <source>Thermal solve</source>
        <translation>热求解</translation>
    </message>
    <message>
        <source>Camera simulation enabled</source>
        <translation>相机仿真已启用</translation>
    </message>
    <message>
        <source>Camera simulation disabled</source>
        <translation>相机仿真已禁用</translation>
    </message>
    <message>
        <source>Camera configuration updated</source>
        <translation>相机配置已更新</translation>
    </message>
    <message>
        <source>Camera display reprocess failed: %1</source>
        <translation>相机显示重处理失败：%1</translation>
    </message>
    <message>
        <source>Camera display updated</source>
        <translation>相机显示已更新</translation>
    </message>
    <message>
        <source>Camera configuration</source>
        <translation>相机配置</translation>
    </message>
    <message>
        <source>Camera display</source>
        <translation>相机显示</translation>
    </message>
    <message>
        <source>Camera parameters</source>
        <translation>相机参数</translation>
    </message>
    <message>
        <source>Export Camera &amp;Products...</source>
        <translation>导出相机产品(&amp;P)...</translation>
    </message>
    <message>
        <source>Commit one device acquisition and write every enabled product (RAW DN, corrected signal, band measurement, apparent temperature, display) with its units and calibration status.</source>
        <translation>提交一次设备采集，并写出所有启用的产品（RAW DN、校正信号、波段测量、表观温度、显示图），附带单位与标定状态。</translation>
    </message>
    <message>
        <source>Export Camera Products</source>
        <translation>导出相机产品</translation>
    </message>
    <message>
        <source>Camera Disabled</source>
        <translation>相机已禁用</translation>
    </message>
    <message>
        <source>Turn the camera simulation on before exporting its products: the products are what the device measured, and with the camera off there is no device.</source>
        <translation>导出相机产品前请先启用相机仿真：产品记录的是设备所测量的内容，相机关闭时就不存在设备。</translation>
    </message>
    <message>
        <source>Could not update the camera product request:
%1</source>
        <translation>无法更新相机产品请求：
%1</translation>
    </message>
    <message>
        <source>Could not capture the camera products:
%1</source>
        <translation>无法采集相机产品：
%1</translation>
    </message>
    <message>
        <source>The acquisition completed but no product was enabled in the camera&apos;s product request.</source>
        <translation>采集已完成，但相机的产品请求中未启用任何产品。</translation>
    </message>
    <message>
        <source>Exported %1 camera product(s) to %2</source>
        <translation type="vanished">已将 %1 个相机产品导出到 %2</translation>
    </message>
    <message>
        <source>&amp;Resolution</source>
        <translation>分辨率(&amp;R)</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>自定义...</translation>
    </message>
    <message>
        <source>Render at a width and height of your choosing</source>
        <translation>按您指定的宽度和高度渲染</translation>
    </message>
    <message>
        <source>&amp;Follow Viewport</source>
        <translation>跟随视口(&amp;F)</translation>
    </message>
    <message>
        <source>Render at the viewport's pixel size times the scale, instead of a fixed size</source>
        <translation>按视口像素尺寸乘以比例渲染，而不是固定尺寸</translation>
    </message>
    <message>
        <source>Fit to &amp;View</source>
        <translation>适应视口(&amp;V)</translation>
    </message>
    <message>
        <source>On: the render is scaled to fit the viewport, up or down. Off: one render pixel per screen pixel, with scrollbars when it is larger than the viewport.</source>
        <translation>开启：渲染图缩放至适应视口（放大或缩小）。关闭：渲染图一个像素对应屏幕一个像素，大于视口时出现滚动条。</translation>
    </message>
    <message>
        <source>Custom Resolution</source>
        <translation>自定义分辨率</translation>
    </message>
    <message>
        <source>Width:</source>
        <translation>宽度：</translation>
    </message>
    <message>
        <source>Height:</source>
        <translation>高度：</translation>
    </message>
    <message>
        <source>Virtual &amp;Ground</source>
        <translation>虚拟地面(&amp;G)</translation>
    </message>
    <message>
        <source>A grey ground plane below the horizon, lit by the sun and sky</source>
        <translation>地平线以下的灰色地面平面，由太阳和天空照亮</translation>
    </message>
    <message>
        <source>Sky &amp;Distribution</source>
        <translation>天空分布(&amp;D)</translation>
    </message>
    <message>
        <source>&amp;Hosek-Wilkie</source>
        <translation>Hosek-Wilkie(&amp;H)</translation>
    </message>
    <message>
        <source>&amp;Isotropic</source>
        <translation>各向同性(&amp;I)</translation>
    </message>
    <message>
        <source>Virtual ground on</source>
        <translation>虚拟地面：开</translation>
    </message>
    <message>
        <source>Virtual ground off</source>
        <translation>虚拟地面：关</translation>
    </message>
    <message>
        <source>Sky distribution: Hosek-Wilkie</source>
        <translation>天空分布：Hosek-Wilkie</translation>
    </message>
    <message>
        <source>Sky distribution: isotropic</source>
        <translation>天空分布：各向同性</translation>
    </message>
    <message>
        <source>Virtual ground</source>
        <translation>虚拟地面</translation>
    </message>
    <message>
        <source>Sky distribution</source>
        <translation>天空分布</translation>
    </message>
    <message>
        <source>Show &amp;Sun Disk</source>
        <translation>显示太阳圆盘(&amp;S)</translation>
    </message>
    <message>
        <source>Draw the sun over the sky as a viewing aid. It is never part of the render: exports, pixel readings and the comparison never contain it.</source>
        <translation>在天空中绘制太阳，仅作观察辅助。它不属于渲染本身：导出、像素读数和对比都不包含它。</translation>
    </message>
    <message>
        <source>Path tracing</source>
        <translation>路径追踪</translation>
    </message>
    <message>
        <source>all</source>
        <translation>全部</translation>
    </message>
    <message>
        <source>Path tracing: max depth %1, %2 sky estimator, radiance terms: %3</source>
        <translation>路径追踪：最大深度 %1，%2 天空估计器，辐亮度分量：%3</translation>
    </message>
    <message>
        <source>&amp;Path Tracing</source>
        <translation>路径追踪(&amp;P)</translation>
    </message>
    <message>
        <source>Max Path &amp;Depth</source>
        <translation>最大路径深度(&amp;D)</translation>
    </message>
    <message>
        <source>The most scattering events one camera ray carries. 0 shades the primary hit with its local terms only.</source>
        <translation>单条相机射线最多携带的散射次数。0 表示只用局部分量着色首个命中点。</translation>
    </message>
    <message>
        <source>Sky &amp;Estimator</source>
        <translation>天空估计器(&amp;E)</translation>
    </message>
    <message>
        <source>&amp;Traced (plain path tracer)</source>
        <translation>追踪（纯路径追踪）(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;Residual (analytic sky + traced residual)</source>
        <translation>残差（解析天空 + 追踪残差）(&amp;R)</translation>
    </message>
    <message>
        <source>Sky &amp;Visibility</source>
        <translation>天空可见性(&amp;V)</translation>
    </message>
    <message>
        <source>Scale the sky&apos;s control variate by each triangle&apos;s measured sky visibility: the same mean, less noise indoors</source>
        <translation>按每个三角形实测的天空可见性缩放天空的控制变量：均值不变，室内噪声更少</translation>
    </message>
    <message>
        <source>Sky P&amp;ortals (Interiors)</source>
        <translation>天空入口（室内）(&amp;O)</translation>
    </message>
    <message>
        <source>Aim part of an indoor bounce through the scene&apos;s thin panes of glass: the same mean, less noise in a room lit through windows, about 10-15% slower</source>
        <translation>把一部分室内弹射朝场景中的薄玻璃窗格方向采样：均值不变，经窗户采光的房间噪声更少，约慢 10-15%</translation>
    </message>
    <message>
        <source>Radiance &amp;Terms</source>
        <translation>辐亮度分量(&amp;T)</translation>
    </message>
    <message>
        <source>&amp;All Terms</source>
        <translation>全部分量(&amp;A)</translation>
    </message>
    <message>
        <source>&amp;Emission</source>
        <translation>自发光(&amp;E)</translation>
    </message>
    <message>
        <source>&amp;Sun</source>
        <translation>太阳(&amp;S)</translation>
    </message>
    <message>
        <source>S&amp;ky</source>
        <translation>天空(&amp;K)</translation>
    </message>
    <message>
        <source>&amp;Indirect</source>
        <translation>间接光(&amp;I)</translation>
    </message>
    <message>
        <source>&amp;Background</source>
        <translation>背景(&amp;B)</translation>
    </message>
    <message>
        <source>&amp;View Path</source>
        <translation>视线路径(&amp;V)</translation>
    </message>
    <message>
        <source>&amp;Other</source>
        <translation>其他(&amp;O)</translation>
    </message>
    <message>
        <source>Which radiance terms the primary vertex keeps. Unticking some takes the render apart and changes the image on purpose; RGB mode has no term split</source>
        <translation>首个顶点保留哪些辐亮度分量。取消勾选一些会把渲染结果拆开，并有意改变图像；RGB 模式没有分量拆分</translation>
    </message>
    <message>
        <source>Display mapping: %1, %2</source>
        <translation>显示映射：%1，%2</translation>
    </message>
    <message>
        <source>Display mapping</source>
        <translation>显示映射</translation>
    </message>
    <message>
        <source>Display &amp;Mapping</source>
        <translation>显示映射(&amp;M)</translation>
    </message>
</context>
<context>
    <name>MaterialEditorPanel</name>
    <message>
        <source> W/mK</source>
        <translation type="vanished"> W/(m·K)</translation>
    </message>
    <message>
        <source>Not solved</source>
        <translation>不参与求解</translation>
    </message>
    <message>
        <source> kg/m3</source>
        <translation type="vanished"> kg/m³</translation>
    </message>
    <message>
        <source> J/kgK</source>
        <translation type="vanished"> J/(kg·K)</translation>
    </message>
    <message>
        <source> m</source>
        <translation> m</translation>
    </message>
    <message>
        <source> W/m2K</source>
        <translation type="vanished"> W/(m²·K)</translation>
    </message>
    <message>
        <source>Conductivity:</source>
        <translation>热导率：</translation>
    </message>
    <message>
        <source>How fast heat moves through the material. Zero leaves this surface out of the solve, keeping whatever temperature it was given.</source>
        <translation>热量在材料中传导的快慢。取 0 则该表面不参与求解，保持它被赋予的温度。</translation>
    </message>
    <message>
        <source>Density:</source>
        <translation>密度：</translation>
    </message>
    <message>
        <source>With the specific heat and the thickness, this is the thermal mass -- how much heat the surface has to gain to warm by a degree.</source>
        <translation>与比热容、厚度一起构成热质量——表面升温 1 度需要吸收多少热量。</translation>
    </message>
    <message>
        <source>Specific heat:</source>
        <translation>比热容：</translation>
    </message>
    <message>
        <source>Heat one kilogram needs to warm by one kelvin.</source>
        <translation>1 千克材料升温 1 开尔文所需的热量。</translation>
    </message>
    <message>
        <source>Thickness:</source>
        <translation>厚度：</translation>
    </message>
    <message>
        <source>How deep the slab is. A thin sheet follows the air within minutes; a masonry wall takes hours, and is still warm after sunset.</source>
        <translation>板体的厚度。薄板几分钟内就跟上气温；砖石墙要数小时，日落后仍然温热。</translation>
    </message>
    <message>
        <source>Convection:</source>
        <translation>对流换热：</translation>
    </message>
    <message>
        <source>Exchange with the air. About 5 in still air, 25 in a brisk wind.</source>
        <translation>与空气的换热。静风约 5，强风约 25。</translation>
    </message>
    <message>
        <source>Solar absorptivity:</source>
        <translation>太阳吸收率：</translation>
    </message>
    <message>
        <source>Fraction of sunlight absorbed. Not the infrared emissivity: fresh snow absorbs almost no sunlight and radiates nearly as a blackbody.</source>
        <translation>吸收阳光的比例。不同于红外发射率：新雪几乎不吸收阳光，却近似黑体辐射。</translation>
    </message>
    <message>
        <source>Adiabatic (nothing behind)</source>
        <translation>绝热（背后无物）</translation>
    </message>
    <message>
        <source>Held at a temperature</source>
        <translation>保持恒温</translation>
    </message>
    <message>
        <source>Back face:</source>
        <translation>背面：</translation>
    </message>
    <message>
        <source>Behind it:</source>
        <translation type="vanished">背后温度：</translation>
    </message>
    <message>
        <source>Not solved: this surface keeps the temperature it is given.</source>
        <translation>不参与求解：该表面保持被赋予的温度。</translation>
    </message>
    <message>
        <source>Time constant about %1 h: how long this surface takes to follow a change in the air around it.</source>
        <translation>时间常数约 %1 小时：该表面跟上周围气温变化所需的时间。</translation>
    </message>
    <message>
        <source>Temperature map:</source>
        <translation>温度贴图：</translation>
    </message>
    <message>
        <source>...</source>
        <translation type="vanished">...</translation>
    </message>
    <message>
        <source>Image whose red channel carries the temperature field, normalised to [0, 1] and mapped to kelvin by the scale and offset below. Leave empty to use the single object temperature.</source>
        <translation>以红通道承载温度场的图像，数值归一化到 [0, 1]，再由下方的量程与下限映射为开尔文。留空则使用单一物体温度。</translation>
    </message>
    <message>
        <source>Map range:</source>
        <translation>贴图量程：</translation>
    </message>
    <message>
        <source>Kelvin spanned by the full [0, 1] of the map. The map is stored as 8 bits, so this divided by 255 is the smallest temperature difference it can hold.</source>
        <translation>贴图 [0, 1] 全程所对应的开尔文跨度。贴图以 8 位存储，因此该值除以 255 即为它能表示的最小温差。</translation>
    </message>
    <message>
        <source>Map floor:</source>
        <translation>贴图下限：</translation>
    </message>
    <message>
        <source>Temperature a map value of 0 stands for.</source>
        <translation>贴图数值 0 所代表的温度。</translation>
    </message>
    <message>
        <source>No map: this surface is one temperature.</source>
        <translation>无贴图：该表面为单一温度。</translation>
    </message>
    <message>
        <source>Map covers %1 K to %2 K in steps of %3 K. A changed path takes effect when the scene is reloaded.</source>
        <translation>贴图覆盖 %1 K 至 %2 K，步长 %3 K。更改路径后需重新加载场景才会生效。</translation>
    </message>
    <message>
        <source>Temperature Map</source>
        <translation>温度贴图</translation>
    </message>
    <message>
        <source>Images (*.png *.exr *.tif *.tiff *.hdr *.jpg);;All files (*)</source>
        <translation>图像 (*.png *.exr *.tif *.tiff *.hdr *.jpg);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Material</source>
        <translation>材质</translation>
    </message>
    <message>
        <source>No material selected</source>
        <translation>未选中材质</translation>
    </message>
    <message>
        <source>Base Color</source>
        <translation type="vanished">基础颜色</translation>
    </message>
    <message>
        <source>PBR Properties</source>
        <translation>PBR 属性</translation>
    </message>
    <message>
        <source>Emissive</source>
        <translation>自发光</translation>
    </message>
    <message>
        <source>Spectrum:</source>
        <translation>光谱：</translation>
    </message>
    <message>
        <source>Level:</source>
        <translation>定标：</translation>
    </message>
    <message>
        <source>None — expand the RGB through D65</source>
        <translation>无——将上方 RGB 经 D65 展开</translation>
    </message>
    <message>
        <source>Match the RGB&apos;s luminance</source>
        <translation>匹配 RGB 的亮度</translation>
    </message>
    <message>
        <source>Absolute (W·m⁻²·sr⁻¹·nm⁻¹)</source>
        <translation>绝对值（W·m⁻²·sr⁻¹·nm⁻¹）</translation>
    </message>
    <message>
        <source>An RGB triple is not a lamp. Without a spectrum the renderer expands the colour above through D65 — a convention, defined only over 380–780 nm, that nothing measured. The infrared bands read no emissive RGB at all, so a light is invisible to them until a spectrum is bound here.</source>
        <translation>RGB 三元组不是一盏灯。没有光谱时，渲染器把上方的颜色经 D65 展开——那是一种约定，只在 380–780 nm 上有定义，并非任何测量的结果。红外波段根本不读取自发光 RGB，因此在这里绑定光谱之前，光源对它们并不存在。</translation>
    </message>
    <message>
        <source>Every built-in but the blackbody family is a relative distribution with no absolute level, so by default the spectrum supplies the shape and the RGB above supplies the brightness — swapping lamps then recolours the scene without re-exposing it. Choose Absolute for a calibrated measurement, where the level is the datum. Absolute is required outside the visible: luminance is a property of the CIE observer, which sees nothing at 10 µm.</source>
        <translation>除黑体族外，所有内置光谱都是没有绝对量级的相对分布，因此默认由光谱给出形状、由上方的 RGB 给出亮度——这样换灯只会改变场景的色彩，而不必重新定曝光。若使用经过定标的实测数据，请选择绝对值，此时量级本身就是基准。可见光以外必须选绝对值：亮度是 CIE 观察者的属性，而它在 10 µm 处什么也看不到。</translation>
    </message>
    <message>
        <source>IR Properties (Thermal)</source>
        <translation>红外属性（热辐射）</translation>
    </message>
    <message>
        <source>Fraction of blackbody radiation emitted (0 = reflective, 1 = perfect emitter)</source>
        <translation>相对黑体辐射的发射比例（0 为完全反射，1 为理想发射体）</translation>
    </message>
    <message>
        <source>Fraction of radiation transmitted through the material (0 = opaque)</source>
        <translation>透过材质的辐射比例（0 为不透明）</translation>
    </message>
    <message>
        <source>Object temperature:</source>
        <translation>物体温度：</translation>
    </message>
    <message>
        <source> K</source>
        <translation> K</translation>
    </message>
    <message>
        <source>Surface temperature of this material. 0 uses the scene ambient; roughly 293 K is room temperature and 310 K is human skin.</source>
        <translation>该材质的表面温度。填 0 表示使用场景环境温度；293 K 约为室温，310 K 约为人体皮肤温度。</translation>
    </message>
    <message>
        <source>Thermal Properties (Solver)</source>
        <translation>热物性（求解器）</translation>
    </message>
    <message>
        <source>Wetness factor:</source>
        <translation>湿润因子：</translation>
    </message>
    <message>
        <source>How much of the surface evaporates: 0 for dry, 1 for open water. Evaporation is why a lawn is ten degrees cooler than the pavement beside it under the same sun.</source>
        <translation>表面有多少在蒸发：0 为干燥，1 为开阔水面。同样的日照下草坪比旁边的路面低十度，靠的就是蒸发。</translation>
    </message>
    <message>
        <source>Exposed on both sides</source>
        <translation>两面暴露</translation>
    </message>
    <message>
        <source>A panel, a sign, a tent: one thin slab with sky on both faces, modelled as two sheets of triangles. Without this the two sheets are solved as separate slabs each insulated against a wall that is not there, so a panel in the sun comes out as hot as if it were bolted to masonry. The rows below then have no interior to describe.</source>
        <translation>面板、标牌、帐篷：一块两面都朝天空的薄板，在资产中被建为两层三角形。不勾选时，这两层会被当作各自背靠一堵并不存在的墙的独立平板来求解，于是阳光下的面板会热得像是被螺栓固定在砖石上。勾选后，下面几行便没有可描述的内部空间。</translation>
    </message>
    <message>
        <source>Convects to what is behind</source>
        <translation>与背后之物对流</translation>
    </message>
    <message>
        <source>Temperature of whatever is behind the surface -- a room, usually. Read when the back face is held at it or convects to it.</source>
        <translation>表面背后之物的温度，通常是房间。在背面恒温于此或与之对流时读取。</translation>
    </message>
    <message>
        <source>Base Colour</source>
        <translation>基础颜色</translation>
    </message>
    <message>
        <source>Scene ambient</source>
        <translation>场景环境温度</translation>
    </message>
    <message>
        <source>Choose a temperature map image</source>
        <translation>选择温度贴图</translation>
    </message>
    <message>
        <source>Temperature behind:</source>
        <translation>背后温度：</translation>
    </message>
    <message>
        <source>Back-face convection:</source>
        <translation>背面对流:</translation>
    </message>
    <message>
        <source>Exchange between the back face and what is behind it. Lower than the front&apos;s: still air in a closed bay rather than wind. Read only when the back face convects.</source>
        <translation>背面与其背后之物之间的换热。低于正面：封闭腔体内的静止空气，而非风。仅在背面对流时读取。</translation>
    </message>
    <message>
        <source>Internal heat:</source>
        <translation>内热源:</translation>
    </message>
    <message>
        <source>A flux entering from behind: an engine, a battery, a compartment. The only way a shaded surface can be the warmest thing in an infrared scene. Absorbed without trace by a back face that is held at a temperature.</source>
        <translation>自背面进入的热流：发动机、电池、舱室。这是阴影中的表面能成为红外场景中最热之物的唯一途径。若背面被恒温固定，该热流会被无痕吸收。</translation>
    </message>
    <message>
        <source> W/(m·K)</source>
        <translation> W/(m·K)</translation>
    </message>
    <message>
        <source> kg/m³</source>
        <translation> kg/m³</translation>
    </message>
    <message>
        <source> J/(kg·K)</source>
        <translation> J/(kg·K)</translation>
    </message>
    <message>
        <source> W/(m²·K)</source>
        <translation> W/(m²·K)</translation>
    </message>
    <message>
        <source> W/m²</source>
        <translation> W/m²</translation>
    </message>
    <message>
        <source>Derive from measured reflectance</source>
        <translation>由实测反射率推导</translation>
    </message>
    <message>
        <source>One minus the reflectance weighted by the scene&apos;s sun and sky, computed by the renderer from the material&apos;s bound spectra. Untick to write a value by hand.</source>
        <translation>1 减去以场景太阳与天空光谱加权的反射率，由渲染器根据材质绑定的光谱计算。取消勾选可手动填写数值。</translation>
    </message>
    <message>
        <source>Transmission and Volume</source>
        <translation>透射与体积</translation>
    </message>
    <message>
        <source>Transmission:</source>
        <translation>透射率：</translation>
    </message>
    <message>
        <source>How much light passes through rather than reflecting. 0 is opaque.</source>
        <translation>有多少光穿透而非反射。0 表示不透明。</translation>
    </message>
    <message>
        <source>Index of refraction: 1.0 air, 1.33 water, 1.5 glass, 2.4 diamond.</source>
        <translation>折射率：空气 1.0、水 1.33、玻璃 1.5、金刚石 2.4。</translation>
    </message>
    <message>
        <source>Dispersion:</source>
        <translation>色散：</translation>
    </message>
    <message>
        <source>Reciprocal Abbe number — how much the index varies with wavelength. 0 is no dispersion; this is what splits white light in a prism, and it is only visible in the spectral modes.</source>
        <translation>阿贝数的倒数——折射率随波长变化的程度。0 表示无色散；棱镜分解白光靠的就是它，且只在光谱模式下可见。</translation>
    </message>
    <message>
        <source>Attenuation distance:</source>
        <translation>衰减距离：</translation>
    </message>
    <message>
        <source>Distance inside the medium at which light reaches the attenuation colour (Beer-Lambert). 0 means no absorption at all.</source>
        <translation>光在介质内走到衰减颜色所需的距离（比尔-朗伯定律）。0 表示完全不吸收。</translation>
    </message>
    <message>
        <source>Attenuation colour:</source>
        <translation>衰减颜色：</translation>
    </message>
    <message>
        <source>Sheen</source>
        <translation>绒面光泽</translation>
    </message>
    <message>
        <source>Sheen colour:</source>
        <translation>绒面光泽颜色：</translation>
    </message>
    <message>
        <source>Colour and strength of the microfibre lobe — velvet, felt, brushed cloth. Black is no sheen, which is the default. The lobe is brightest where the surface turns away from the camera, so it reads as a rim rather than a highlight.</source>
        <translation>细纤维散射瓣的颜色与强度——天鹅绒、毛毡、磨毛织物。黑色表示没有绒面光泽，也是默认值。该散射瓣在表面背离相机处最亮，因此看起来是一圈轮廓光，而不是高光。</translation>
    </message>
    <message>
        <source>Sheen roughness:</source>
        <translation>绒面光泽粗糙度：</translation>
    </message>
    <message>
        <source>How spread out the fibre scattering is. Low values give a tight bright rim, high values a broad sheen over the whole surface. Independent of the roughness above, which describes the surface under the fibres.</source>
        <translation>纤维散射的扩散程度。数值低时是一圈紧致的亮边，数值高时整个表面泛起大片绒光。与上方的粗糙度相互独立——后者描述的是纤维之下的表面。</translation>
    </message>
    <message>
        <source>Surface extensions</source>
        <translation>表面扩展</translation>
    </message>
    <message>
        <source>Specular:</source>
        <translation>镜面反射：</translation>
    </message>
    <message>
        <source>How much dielectric reflection this surface has, from none to the full amount its refractive index implies. The default is 1, not 0 — lowering it removes the highlight a plastic or a painted surface would otherwise have. Metals are unaffected.</source>
        <translation>该表面有多少电介质反射，从完全没有到其折射率所对应的全部。默认值是 1 而不是 0——调低会去掉塑料或涂装表面本该有的高光。金属不受影响。</translation>
    </message>
    <message>
        <source>Specular colour:</source>
        <translation>镜面反射颜色：</translation>
    </message>
    <message>
        <source>Tints the dielectric reflection. White leaves it alone. Black removes the highlight seen head-on while leaving the rim at grazing angles, which is how some fabrics are authored.</source>
        <translation>给电介质反射着色。白色不作改变。黑色会去掉正面看到的高光，而保留掠射角下的边缘反射——有些织物就是这样制作的。</translation>
    </message>
    <message>
        <source>Anisotropy:</source>
        <translation>各向异性：</translation>
    </message>
    <message>
        <source>Stretches the highlight along the surface&apos;s tangent — brushed metal, hair, vinyl. Zero is a round highlight. This only ever roughens the one direction; it never sharpens the other.

A mesh with no tangent data gets an arbitrary direction, and the log says so when it happens.</source>
        <translation>沿表面切线方向拉伸高光——拉丝金属、毛发、乙烯基。零表示圆形高光。它只会让一个方向变粗糙，绝不会让另一个方向变锐利。

没有切线数据的网格会得到一个任意方向，发生时日志会说明。</translation>
    </message>
    <message>
        <source>Anisotropy rotation:</source>
        <translation>各向异性旋转：</translation>
    </message>
    <message>
        <source>Turns the stretch direction, in radians, counter-clockwise from the tangent. Has no visible effect while the strength above is zero.</source>
        <translation>以弧度为单位，从切线起逆时针转动拉伸方向。上方强度为零时没有可见效果。</translation>
    </message>
    <message>
        <source>Clearcoat:</source>
        <translation>清漆层：</translation>
    </message>
    <message>
        <source>A thin lacquer over everything else — car paint, varnished wood. It adds its own reflection and dims what is underneath, emission included, by exactly what it reflects away.

In the thermal bands this does nothing on its own: a lacquer&apos;s visible 4% reflectance is fiction at 10 microns, so those bands act on a measured curve or not at all.</source>
        <translation>覆盖在其他一切之上的一层薄漆——汽车漆、清漆木材。它加上自己的反射，并把下方的一切（包括自发光）按它反射掉的那一部分调暗。

在热波段它本身不起作用：清漆在可见光下 4% 的反射率放到 10 微米处是虚构的，因此那些波段要么依据实测曲线，要么什么也不做。</translation>
    </message>
    <message>
        <source>Clearcoat roughness:</source>
        <translation>清漆层粗糙度：</translation>
    </message>
    <message>
        <source>How polished the coat is, independent of the surface beneath it. Zero is a mirror finish.</source>
        <translation>漆层本身有多光亮，与其下的表面无关。零表示镜面般的抛光。</translation>
    </message>
    <message>
        <source>Diffuse transmission:</source>
        <translation>漫透射：</translation>
    </message>
    <message>
        <source>Light scattered through the surface and out the other side — leaves, paper, thin porcelain. It takes energy from the diffuse reflection rather than adding to it, so at 1 the surface reflects no diffuse at all and is only lit from behind.</source>
        <translation>光穿过表面并从另一侧散射出去——树叶、纸张、薄瓷器。它从漫反射中取走能量，而不是额外增加，因此取 1 时表面完全不漫反射，只能由背后照亮。</translation>
    </message>
    <message>
        <source>Transmission colour:</source>
        <translation>透射颜色：</translation>
    </message>
    <message>
        <source>Tints what passes through. White passes everything the factor allows.</source>
        <translation>给穿过的光着色。白色让系数允许的一切原样通过。</translation>
    </message>
    <message>
        <source>Alpha mode:</source>
        <translation>Alpha 模式：</translation>
    </message>
    <message>
        <source>Opaque</source>
        <translation>不透明</translation>
    </message>
    <message>
        <source>Mask (cut-out)</source>
        <translation>遮罩（镂空）</translation>
    </message>
    <message>
        <source>Blend</source>
        <translation>混合</translation>
    </message>
    <message>
        <source>How the base colour&apos;s alpha is read.

Opaque ignores it. Mask makes a hole wherever alpha falls below the cutoff — a crisp edge, which is what foliage and chain-link want. Blend treats alpha as partial coverage and resolves it across samples, so it looks grainy until the render settles.

A hole is a hole in every band: in the infrared you see whatever is behind it, at that thing&apos;s own temperature.

This has no effect on a material that also has transmission — refraction and coverage are different things, and applying both would remove the surface twice.</source>
        <translation>如何读取基础颜色的 alpha。

不透明会忽略它。遮罩在 alpha 低于阈值处开孔——边缘干脆利落，正是树叶和铁丝网所需要的。混合把 alpha 当作部分覆盖率，并在多次采样之间求解，因此在渲染收敛之前会显得有颗粒感。

孔在每个波段里都是孔：在红外波段，你看到的是它背后的东西，以及那个东西自己的温度。

对同时具有透射的材质，这一项没有效果——折射与覆盖率是两回事，两者同时生效会把表面移除两次。</translation>
    </message>
    <message>
        <source>Alpha cutoff:</source>
        <translation>Alpha 阈值：</translation>
    </message>
    <message>
        <source>Where Mask puts the boundary. Alpha at or above this is surface, below it is hole. Ignored by the other two modes.</source>
        <translation>遮罩把边界放在哪里。alpha 大于等于此值算表面，小于则算孔。另外两种模式会忽略它。</translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation>材质 %1</translation>
    </message>
    <message>
        <source>This material carries full spectral IR curves from the material generator. The three values below are a two-point summary of them; editing one replaces the curves.</source>
        <translation>该材质带有材质生成器产生的完整红外光谱曲线。下面三个数值只是这些曲线的两点概括；修改其中任意一项都会替换掉曲线。</translation>
    </message>
    <message>
        <source>Replace spectral curves?</source>
        <translation>是否替换光谱曲线？</translation>
    </message>
    <message>
        <source>This material&apos;s infrared response is stored as full spectral curves. Editing this value replaces them with two constant sample points.

Replace the curves?</source>
        <translation>该材质的红外响应以完整光谱曲线的形式保存。修改此数值会把它们替换为两个常数采样点。

是否替换这些曲线？</translation>
    </message>
    <message>
        <source>Select Base Colour</source>
        <translation>选择基础色</translation>
    </message>
    <message>
        <source>No spectrum: the RGB above is expanded as sigmoid(rgb) × D65, which is a convention rather than a measurement and is defined only over 380–780 nm. The SWIR, NIR, MWIR and LWIR bands read no emissive RGB, so this light does not exist for them.</source>
        <translation>没有光谱：上方的 RGB 按 sigmoid(rgb) × D65 展开，那是一种约定而非测量，并且只在 380–780 nm 上有定义。SWIR、NIR、MWIR 和 LWIR 波段不读取自发光 RGB，因此这盏灯对它们并不存在。</translation>
    </message>
    <message>
        <source>Measured over %1–%2 nm. Emission is zero outside that span, never held flat, so a band beyond it renders this light dark rather than inventing output for it.</source>
        <translation>实测范围为 %1–%2 nm。该范围之外发射为零，绝不按端点保持不变，因此超出它的波段会把这盏灯渲染成暗的，而不是为它虚构输出。</translation>
    </message>
    <message>
        <source>This one stops at the visible: use blackbody_&lt;T&gt;k for an infrared band, which is a formula and spans every band.</source>
        <translation>这一条只到可见光为止：红外波段请使用 blackbody_&lt;T&gt;k，它是一个公式，覆盖所有波段。</translation>
    </message>
    <message>
        <source>Bound to &apos;%1&apos;. Emission is zero outside the table&apos;s own span, never held flat.</source>
        <translation>已绑定到“%1”。表格自身范围之外发射为零，绝不按端点保持不变。</translation>
    </message>
    <message>
        <source>Warning: ε + τ &gt; 1 (violates energy conservation)</source>
        <translation>警告：ε + τ &gt; 1（违反能量守恒）</translation>
    </message>
    <message>
        <source>Reflectance ρ = %1</source>
        <translation>反射率 ρ = %1</translation>
    </message>
    <message>
        <source>Attenuation Colour</source>
        <translation>衰减颜色</translation>
    </message>
    <message>
        <source>Specular Colour</source>
        <translation>镜面反射颜色</translation>
    </message>
    <message>
        <source>Diffuse Transmission Colour</source>
        <translation>漫透射颜色</translation>
    </message>
    <message>
        <source>Sheen Colour</source>
        <translation>绒面光泽颜色</translation>
    </message>
    <message>
        <source>Emissivity:</source>
        <translation>发射率：</translation>
    </message>
    <message>
        <source>Transmittance:</source>
        <translation>透过率：</translation>
    </message>
    <message>
        <source>Select Base Color</source>
        <translation type="vanished">选择基础色</translation>
    </message>
    <message>
        <source>Set IR properties for thermal rendering</source>
        <translation>设置红外属性以进行热辐射渲染</translation>
    </message>
    <message>
        <source>Metallic:</source>
        <translation>金属度:</translation>
    </message>
    <message>
        <source>Roughness:</source>
        <translation>粗糙度:</translation>
    </message>
    <message>
        <source>IOR:</source>
        <translation>折射率:</translation>
    </message>
</context>
<context>
    <name>OfflineExport</name>
    <message>
        <source>could not write %1</source>
        <translation>无法写入 %1</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <source>Preferences</source>
        <translation>首选项</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>外观</translation>
    </message>
    <message>
        <source>Theme:</source>
        <translation>主题：</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <source>Interface language:</source>
        <translation>界面语言：</translation>
    </message>
    <message>
        <source>Screenshots and image export</source>
        <translation>截图与图像导出</translation>
    </message>
    <message>
        <source>Save location:</source>
        <translation>保存位置：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览...</translation>
    </message>
    <message>
        <source>Restore Defaults</source>
        <translation>恢复默认值</translation>
    </message>
    <message>
        <source>Screenshots are written as a matching pair, named YYYY-MM-DD_HH-MM-SS-mmm:
• EXR — the displayed image at full precision, including display mapping
• PNG — an 8-bit sRGB preview
File → Export Image writes the unmapped render instead.</source>
        <translation>截图成对写出，文件名格式为 YYYY-MM-DD_HH-MM-SS-mmm：
• EXR —— 视口所显示画面的全精度版本，含显示映射
• PNG —— 8 位 sRGB 预览图
「文件 → 导出图像」写出的则是未经映射的渲染结果。</translation>
    </message>
    <message>
        <source>Select screenshot save location</source>
        <translation>选择截图保存位置</translation>
    </message>
</context>
<context>
    <name>PropertiesPanel</name>
    <message>
        <source>Properties</source>
        <translation>属性</translation>
    </message>
    <message>
        <source>Nothing selected.
Pick a node or a material in the scene tree.</source>
        <translation>当前没有选中任何对象。
请在场景树中选择一个节点或材质。</translation>
    </message>
    <message>
        <source>Transform</source>
        <translation>变换</translation>
    </message>
    <message>
        <source>Position:</source>
        <translation>位置：</translation>
    </message>
    <message>
        <source>Rotation (°):</source>
        <translation>旋转（°）：</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>缩放：</translation>
    </message>
    <message>
        <source>Edit Material</source>
        <translation>编辑材质</translation>
    </message>
    <message numerus="yes">
        <source>%n nodes selected. Drag in the viewport to transform them together.</source>
        <translation>
            <numerusform>已选中 %n 个节点。在视口中拖动可一并变换。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <source>Quantiloom SDK mismatch</source>
        <translation>Quantiloom SDK 不匹配</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 服务</translation>
    </message>
    <message>
        <source>%1 is not a port number from 1 to 65535. The MCP server was not started.</source>
        <translation>%1 不是 1 到 65535 之间的端口号。MCP 服务未启动。</translation>
    </message>
    <message>
        <source>Qt could not create a Vulkan device. The selected GPU is most likely missing the ray tracing extensions this renderer needs. On a laptop with both an integrated and a discrete GPU, check that Quantiloom is running on the discrete one.</source>
        <translation type="vanished">Qt 无法创建 Vulkan 设备。所选 GPU 很可能不支持本渲染器所需的光线追踪扩展。若使用同时具备核显与独显的笔记本，请确认 Quantiloom 运行在独立显卡上。</translation>
    </message>
    <message>
        <source>No GPU on this machine has what the renderer needs:

%1</source>
        <translation>这台计算机上没有满足渲染器要求的 GPU：

%1</translation>
    </message>
    <message>
        <source>The renderer could not start:

%1</source>
        <translation>渲染器无法启动：

%1</translation>
    </message>
    <message>
        <source>Render context not initialized</source>
        <translation>渲染上下文尚未初始化</translation>
    </message>
    <message>
        <source>Compiling shaders — first run may take a few minutes</source>
        <translation>正在编译着色器 —— 首次运行可能需要几分钟</translation>
    </message>
    <message>
        <source>Scene loaded successfully</source>
        <translation>场景加载成功</translation>
    </message>
    <message>
        <source>Failed to load scene: %1</source>
        <translation>场景加载失败：%1</translation>
    </message>
    <message>
        <source>Failed to load configuration: %1</source>
        <translation>加载配置失败：%1</translation>
    </message>
    <message numerus="yes">
        <source>Scene loaded with %n warning(s): %1</source>
        <translation>
            <numerusform>场景已加载，有 %n 条警告：%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The renderer is not ready yet.</source>
        <translation>渲染器尚未就绪。</translation>
    </message>
    <message>
        <source>could not write %1</source>
        <translation type="vanished">无法写入 %1</translation>
    </message>
</context>
<context>
    <name>RenderSettingsPanel</name>
    <message>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <source>Quality</source>
        <translation>质量</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>自定义...</translation>
    </message>
    <message>
        <source>Render</source>
        <translation>渲染</translation>
    </message>
    <message>
        <source>Accumulated samples:</source>
        <translation>已累积采样数：</translation>
    </message>
    <message>
        <source>Target samples:</source>
        <translation>目标采样数：</translation>
    </message>
    <message>
        <source>Custom samples:</source>
        <translation>自定义采样数：</translation>
    </message>
    <message>
        <source>Render resolution:</source>
        <translation>渲染分辨率：</translation>
    </message>
    <message>
        <source>Follows the viewport size.</source>
        <translation type="vanished">跟随视口尺寸。</translation>
    </message>
    <message>
        <source>Scene</source>
        <translation>场景</translation>
    </message>
    <message>
        <source>Vertex colours:</source>
        <translation>顶点颜色：</translation>
    </message>
    <message>
        <source>Whether the model&apos;s vertex colours (glTF COLOR_0) tint its surfaces. A Minecraft export keeps the biome tint of grass, leaves and water there. Changing it reloads the scene.</source>
        <translation>模型的顶点颜色（glTF COLOR_0）是否为表面染色。Minecraft 导出的场景在其中保存草、树叶和水的群系染色。更改后会重新载入场景。</translation>
    </message>
    <message>
        <source>Display Mapping</source>
        <translation>显示映射</translation>
    </message>
    <message>
        <source>Actions</source>
        <translation>操作</translation>
    </message>
    <message>
        <source>Reset Accumulation</source>
        <translation>重置累积</translation>
    </message>
    <message>
        <source>Clear accumulated samples and restart rendering</source>
        <translation>清空已累积的采样并重新开始渲染</translation>
    </message>
    <message>
        <source>Export Image...</source>
        <translation>导出图像...</translation>
    </message>
    <message>
        <source>Save the raw render, without display mapping</source>
        <translation>保存原始渲染结果，不含显示映射</translation>
    </message>
    <message>
        <source>Export EXR when the target is reached</source>
        <translation>达到目标采样数时导出 EXR</translation>
    </message>
    <message>
        <source>Writes beside the open configuration, named after it and the sample count. Has no effect in Infinite mode, which has no target to reach.</source>
        <translation>写入到已打开配置的同目录，以配置名和采样数命名。无限模式没有目标采样数，此项不生效。</translation>
    </message>
    <message>
        <source>No scene loaded.</source>
        <translation>未加载场景。</translation>
    </message>
    <message>
        <source>Only available for Minecraft scenes.</source>
        <translation>仅 Minecraft 场景可用。</translation>
    </message>
    <message>
        <source>This Minecraft scene carries no vertex colours (COLOR_0).</source>
        <translation>该 Minecraft 场景不含顶点颜色（COLOR_0）。</translation>
    </message>
    <message>
        <source>In effect: on (biome tint from COLOR_0)</source>
        <translation>生效：开启（来自 COLOR_0 的群系染色）</translation>
    </message>
    <message>
        <source>Not in effect</source>
        <translation>未生效</translation>
    </message>
    <message>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
    <message>
        <source>%1 / ∞</source>
        <translation>%1 / ∞</translation>
    </message>
    <message>
        <source>%1 x %2</source>
        <translation type="vanished">%1 × %2</translation>
    </message>
    <message>
        <source>Resolution</source>
        <translation>分辨率</translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation>模式：</translation>
    </message>
    <message>
        <source>Fixed resolution</source>
        <translation>固定分辨率</translation>
    </message>
    <message>
        <source>Follow viewport</source>
        <translation>跟随视口</translation>
    </message>
    <message>
        <source>Fixed renders at exactly the size below, however large the viewport is. Follow viewport renders at the viewport's pixel size times the scale.</source>
        <translation>固定分辨率按下方的尺寸渲染，与视口大小无关；跟随视口则按视口像素尺寸乘以比例渲染。</translation>
    </message>
    <message>
        <source>Preset:</source>
        <translation>预设：</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <source>Width:</source>
        <translation>宽度：</translation>
    </message>
    <message>
        <source>Height:</source>
        <translation>高度：</translation>
    </message>
    <message>
        <source>Follow scale:</source>
        <translation>跟随比例：</translation>
    </message>
    <message>
        <source>Fit to view</source>
        <translation>适应视口</translation>
    </message>
    <message>
        <source>On: the render is scaled to fit the viewport, up or down. Off: one render pixel per screen pixel, with scrollbars when it is larger than the viewport.</source>
        <translation>开启：渲染图缩放至适应视口（放大或缩小）。关闭：渲染图一个像素对应屏幕一个像素，大于视口时出现滚动条。</translation>
    </message>
    <message>
        <source>The size the renderer is tracing at now, and how much the viewport magnifies it (100% is one render pixel per screen pixel).</source>
        <translation>渲染器当前的追踪尺寸，以及视口对它的放大倍数（100% 即渲染图一个像素对应屏幕一个像素）。</translation>
    </message>
    <message>
        <source>%1 x %2  -  zoom %3%</source>
        <translation>%1 x %2  -  缩放 %3%</translation>
    </message>
    <message>
        <source>Path tracing</source>
        <translation>路径追踪</translation>
    </message>
    <message>
        <source>Max path depth:</source>
        <translation>最大路径深度：</translation>
    </message>
    <message>
        <source>The most scattering events one camera ray carries, 0 to 8. 0 shades the primary hit with its local terms only; what lies past the cut is the analytic sky, not black. Changes the image on purpose.</source>
        <translation>单条相机射线最多携带的散射次数，0 到 8。0 表示只用局部分量着色首个命中点；截断之后的部分取解析天空，而不是黑色。会有意改变图像。</translation>
    </message>
    <message>
        <source>Sky estimator:</source>
        <translation>天空估计器：</translation>
    </message>
    <message>
        <source>Residual (analytic sky + traced residual)</source>
        <translation>残差（解析天空 + 追踪残差）</translation>
    </message>
    <message>
        <source>Traced (plain path tracer)</source>
        <translation>追踪（纯路径追踪）</translation>
    </message>
    <message>
        <source>How a vertex owes the sky it reflects. Residual: an analytic sky term plus a traced occlusion residual. Traced: no analytic term, the bounce ray carries all of it, as in a plain path tracer. Changes the image on purpose. RGB mode has no traced estimator and keeps Residual.</source>
        <translation>顶点如何得到所反射的天空光。残差：解析天空项加上追踪得到的遮挡残差。追踪：没有解析项，由反弹射线承担全部，等同于纯路径追踪。会有意改变图像。RGB 模式没有追踪估计器，始终使用残差。</translation>
    </message>
    <message>
        <source>Sky visibility</source>
        <translation>天空可见性</translation>
    </message>
    <message>
        <source>Scales the sky&apos;s control variate by each triangle&apos;s measured sky visibility. The same mean with less noise indoors; it moves noise, not the image.</source>
        <translation>按每个三角形实测的天空可见性缩放天空的控制变量。均值不变，室内噪声更少；它只改变噪声，不改变图像。</translation>
    </message>
    <message>
        <source>Sky portals (interiors)</source>
        <translation>天空入口（室内）</translation>
    </message>
    <message>
        <source>Aims part of an indoor diffuse bounce through the scene&apos;s thin panes of glass. Helps rooms lit through windows and costs about 10-15% in time; it moves noise, not the mean.</source>
        <translation>把一部分室内漫反射弹射朝场景中的薄玻璃窗格方向采样。有利于经窗户采光的房间，约增加 10-15% 的耗时；它只改变噪声，不改变均值。</translation>
    </message>
    <message>
        <source>Radiance terms:</source>
        <translation>辐亮度分量：</translation>
    </message>
    <message>
        <source>Which radiance terms the primary vertex keeps. All checked is the normal image; unchecking some takes the render apart and changes the image on purpose. RGB mode has no term split and always renders all of them.</source>
        <translation>首个顶点保留哪些辐亮度分量。全部勾选即正常图像；取消勾选一些会把渲染结果拆开，并有意改变图像。RGB 模式没有分量拆分，始终渲染全部分量。</translation>
    </message>
    <message>
        <source>Emission</source>
        <translation>自发光</translation>
    </message>
    <message>
        <source>Sun</source>
        <translation>太阳</translation>
    </message>
    <message>
        <source>Sky</source>
        <translation>天空</translation>
    </message>
    <message>
        <source>Indirect</source>
        <translation>间接光</translation>
    </message>
    <message>
        <source>Background</source>
        <translation>背景</translation>
    </message>
    <message>
        <source>View path</source>
        <translation>视线路径</translation>
    </message>
    <message>
        <source>Other</source>
        <translation>其他</translation>
    </message>
</context>
<context>
    <name>SceneTreePanel</name>
    <message>
        <source>Meshes</source>
        <translation>网格</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Scene</source>
        <translation>场景</translation>
    </message>
    <message>
        <source>Group</source>
        <translation>组</translation>
    </message>
    <message>
        <source>Nodes (%1)</source>
        <translation>节点 (%1)</translation>
    </message>
    <message>
        <source>Materials (%1)</source>
        <translation>材质 (%1)</translation>
    </message>
    <message>
        <source>Textures (%1)</source>
        <translation>纹理 (%1)</translation>
    </message>
    <message>
        <source>Node</source>
        <translation>节点</translation>
    </message>
    <message>
        <source>Filter by name...</source>
        <translation>按名称过滤……</translation>
    </message>
    <message>
        <source>Open a scene to see its contents.</source>
        <translation>打开场景后可在此查看其内容。</translation>
    </message>
    <message>
        <source>Node %1</source>
        <translation>节点 %1</translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation>材质 %1</translation>
    </message>
    <message>
        <source>Material</source>
        <translation>材质</translation>
    </message>
    <message>
        <source>Texture %1</source>
        <translation>纹理 %1</translation>
    </message>
    <message>
        <source>Statistics</source>
        <translation>统计</translation>
    </message>
    <message>
        <source>Info</source>
        <translation>信息</translation>
    </message>
    <message>
        <source>Triangles</source>
        <translation>三角形</translation>
    </message>
    <message>
        <source>Vertices</source>
        <translation>顶点</translation>
    </message>
</context>
<context>
    <name>SdkGuard</name>
    <message>
        <source>%1 next to the executable is not the library this build was linked against.

Loaded:       %2
Built against: %3

The SDK&apos;s public types are source-compatible but not binary-compatible across updates, so continuing would be undefined behaviour with no visible error. Rebuild:

    cd /mnt/h/Quantiloom-Qt &amp;&amp; ./build_wsl.sh</source>
        <translation type="vanished">可执行文件旁的 %1 并不是本次构建所链接的那个库。

已加载：      %2
构建时使用：  %3

SDK 的公开类型在版本之间保持源码兼容，但并不保持二进制兼容，继续运行属于未定义行为，且不会给出任何可见错误。请重新构建：

    cd /mnt/h/Quantiloom-Qt &amp;&amp; ./build_wsl.sh</translation>
    </message>
    <message>
        <source>The Quantiloom SDK at %1 has been reinstalled since this executable was built. This run uses the older library and will not reflect the current core.

Rebuild with:
    cd /mnt/h/Quantiloom-Qt &amp;&amp; ./build_wsl.sh</source>
        <translation type="vanished">位于 %1 的 Quantiloom SDK 在本可执行文件构建之后被重新安装过。本次运行使用的是较旧的库，不会反映当前的核心实现。

请重新构建：
    cd /mnt/h/Quantiloom-Qt &amp;&amp; ./build_wsl.sh</translation>
    </message>
    <message>
        <source>%1 next to the executable is not the library this build was linked against.

Loaded:       %2
Built against: %3

The SDK&apos;s public types are source-compatible but not binary-compatible across updates, so continuing would be undefined behaviour with no visible error. Rebuild:

    %4</source>
        <translation>可执行文件旁的 %1 并不是本次构建所链接的那个库。

已加载：      %2
构建时使用：  %3

SDK 的公开类型在版本之间保持源码兼容，但并不保持二进制兼容，因此继续运行属于没有可见报错的未定义行为。请重新构建：

    %4</translation>
    </message>
    <message>
        <source>The Quantiloom SDK at %1 has been reinstalled since this executable was built. This run uses the older library and will not reflect the current core.

Rebuild with:
    %2</source>
        <translation>位于 %1 的 Quantiloom SDK 在本可执行文件构建之后被重新安装过。本次运行使用的是较旧的库，不会反映当前的核心实现。

请重新构建：
    %2</translation>
    </message>
</context>
<context>
    <name>SensorPanel</name>
    <message>
        <source>Camera</source>
        <translation>相机</translation>
    </message>
    <message>
        <source>Generic CMOS (visible, Bayer, global)</source>
        <translation>通用 CMOS（可见光，Bayer，全局快门）</translation>
    </message>
    <message>
        <source>Generic InGaAs (SWIR, mono)</source>
        <translation>通用 InGaAs（SWIR，单色）</translation>
    </message>
    <message>
        <source>Generic cooled photon IR (MWIR, mono)</source>
        <translation>通用制冷光子型红外（MWIR，单色）</translation>
    </message>
    <message>
        <source>Generic uncooled thermal IR (LWIR, mono)</source>
        <translation>通用非制冷热型红外（LWIR，单色）</translation>
    </message>
    <message>
        <source>Allied Vision Alvium 1800 U-507 (mono)</source>
        <translation>Allied Vision Alvium 1800 U-507（单色）</translation>
    </message>
    <message>
        <source>Allied Vision Alvium 1800 U-507 (colour)</source>
        <translation>Allied Vision Alvium 1800 U-507（彩色）</translation>
    </message>
    <message>
        <source>Hamamatsu C12741-11 (−60 °C)</source>
        <translation>Hamamatsu C12741-11（−60 °C）</translation>
    </message>
    <message>
        <source>Hamamatsu C12741-11 (−70 °C)</source>
        <translation>Hamamatsu C12741-11（−70 °C）</translation>
    </message>
    <message>
        <source>Detector</source>
        <translation>探测器</translation>
    </message>
    <message>
        <source>Optics</source>
        <translation>光学系统</translation>
    </message>
    <message>
        <source>Readout</source>
        <translation>读出</translation>
    </message>
    <message>
        <source>Photon Detector</source>
        <translation>光子探测器</translation>
    </message>
    <message>
        <source>Thermal Detector</source>
        <translation>热探测器</translation>
    </message>
    <message>
        <source>Image Signal Processor</source>
        <translation>图像信号处理 (ISP)</translation>
    </message>
    <message>
        <source>Infrared Display</source>
        <translation>红外显示</translation>
    </message>
    <message>
        <source>Coverage and Calibration</source>
        <translation>波段覆盖与标定</translation>
    </message>
    <message>
        <source>Thermography</source>
        <translation>热成像反演</translation>
    </message>
    <message>
        <source>Display Grading</source>
        <translation>显示调色</translation>
    </message>
    <message>
        <source>Display Noise</source>
        <translation>显示噪声</translation>
    </message>
    <message>
        <source>Enable Camera Simulation</source>
        <translation>启用相机仿真</translation>
    </message>
    <message>
        <source>Auto (Airy)</source>
        <translation>自动（Airy 衍射）</translation>
    </message>
    <message>
        <source>Photon Shot Noise (Poisson)</source>
        <translation>光子散粒噪声 (泊松)</translation>
    </message>
    <message>
        <source>Enable Read Noise</source>
        <translation>启用读出噪声</translation>
    </message>
    <message>
        <source>Enable Dark Current</source>
        <translation>启用暗电流</translation>
    </message>
    <message>
        <source>Fixed Pattern Noise (FPN)</source>
        <translation>固定图案噪声 (FPN)</translation>
    </message>
    <message>
        <source>Enable NUC</source>
        <translation>启用非均匀性校正</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>From lens transmission</source>
        <translation>由镜头透过率推导</translation>
    </message>
    <message>
        <source>Auto Exposure</source>
        <translation>自动曝光</translation>
    </message>
    <message>
        <source>Auto White Balance</source>
        <translation>自动白平衡</translation>
    </message>
    <message>
        <source>Denoise</source>
        <translation>降噪</translation>
    </message>
    <message>
        <source>Sharpen</source>
        <translation>锐化</translation>
    </message>
    <message>
        <source>Empirical Display Noise</source>
        <translation>经验显示噪声</translation>
    </message>
    <message>
        <source>Temporal Drift</source>
        <translation>时间漂移</translation>
    </message>
    <message>
        <source>Write a temperature map when rendering</source>
        <translation>渲染时输出温度图</translation>
    </message>
    <message>
        <source>Custom (current values)</source>
        <translation>自定义（当前值）</translation>
    </message>
    <message>
        <source>Photon counting</source>
        <translation>光子计数</translation>
    </message>
    <message>
        <source>Thermal (bolometer)</source>
        <translation>热式（微测辐射热计）</translation>
    </message>
    <message>
        <source>Monochrome</source>
        <translation>单色</translation>
    </message>
    <message>
        <source>Multi-channel</source>
        <translation>多通道</translation>
    </message>
    <message>
        <source>Global</source>
        <translation>全局</translation>
    </message>
    <message>
        <source>Rolling</source>
        <translation>卷帘</translation>
    </message>
    <message>
        <source>Linear AGC</source>
        <translation>线性 AGC</translation>
    </message>
    <message>
        <source>Histogram Equalize</source>
        <translation>直方图均衡</translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation>CLAHE</translation>
    </message>
    <message>
        <source>White-hot</source>
        <translation>白热</translation>
    </message>
    <message>
        <source>Black-hot</source>
        <translation>黑热</translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation>铁红 (Ironbow)</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <translation>彩虹</translation>
    </message>
    <message>
        <source>Viridis</source>
        <translation>Viridis</translation>
    </message>
    <message>
        <source>Preset:</source>
        <translation>预设：</translation>
    </message>
    <message>
        <source>A device to start from. Editing any value afterwards makes the camera Custom.</source>
        <translation>作为起点的设备。之后修改任何数值，相机即变为自定义。</translation>
    </message>
    <message>
        <source>Detector Type:</source>
        <translation>探测器类型：</translation>
    </message>
    <message>
        <source>Photon detectors count electrons; thermal detectors (bolometers) respond to absorbed power with a time constant.</source>
        <translation>光子探测器计数电子；热探测器（测辐射热计）以一定时间常数响应吸收的功率。</translation>
    </message>
    <message>
        <source>Colour Filter Array:</source>
        <translation>彩色滤波阵列：</translation>
    </message>
    <message>
        <source>How one scalar per pixel maps to colour channels. Monochrome reads one channel; Bayer patterns alternate R/G/B filters; multi-channel reads up to three channels per pixel.</source>
        <translation>每个像素的一个标量如何映射到颜色通道。单色读取一个通道；Bayer 图案交替排列 R/G/B 滤波；多通道每像素读取至多三个通道。</translation>
    </message>
    <message>
        <source>Focal Length:</source>
        <translation>焦距:</translation>
    </message>
    <message>
        <source>Lens focal length. With the pixel pitch it sets the angular size of a pixel, and so how much of the scene one pixel averages.</source>
        <translation>镜头焦距。与像元间距共同决定单个像素的角尺寸，也就决定了一个像素平均了多大范围的场景。</translation>
    </message>
    <message>
        <source>Aperture:</source>
        <translation>光圈:</translation>
    </message>
    <message>
        <source>f-number, focal length divided by entrance pupil diameter. Lower collects more light: irradiance on the detector goes as 1/(1 + 4 f-number squared).</source>
        <translation>f 数，即焦距除以入瞳直径。数值越小进光越多：探测器上的辐照度正比于 1/(1 + 4 f 数的平方)。</translation>
    </message>
    <message>
        <source>Pixel Pitch:</source>
        <translation>像元尺寸:</translation>
    </message>
    <message>
        <source>Centre-to-centre spacing of the detector elements. Sets how much area collects photons for one pixel.</source>
        <translation>探测器单元的中心间距。决定单个像素用多大面积收集光子。</translation>
    </message>
    <message>
        <source>PSF Width:</source>
        <translation>PSF 宽度:</translation>
    </message>
    <message>
        <source>Gaussian blur width of the point spread function, in pixels. Auto derives it from the aperture and wavelength; setting it here holds the blur fixed while the aperture varies, and 0 disables it.</source>
        <translation>点扩散函数的高斯模糊宽度，以像素计。「自动」由光圈与波长推导；在此指定可在光圈变化时保持模糊宽度不变，填 0 则不做模糊。</translation>
    </message>
    <message>
        <source>Focal length in pixels, as a calibration reports it.</source>
        <translation>以像素表示的焦距，即标定结果给出的值。</translation>
    </message>
    <message>
        <source>Lens Temperature:</source>
        <translation>镜头温度:</translation>
    </message>
    <message>
        <source>Temperature of the optics. A lens at room temperature emits in the infrared, and a cooled detector counts that emission as background photons -- signal it must subtract and shot noise it cannot. Off leaves the lens out.</source>
        <translation type="vanished">光学系统的温度。室温下的镜头会发出红外辐射，制冷探测器把这部分辐射计为背景光子——其信号必须扣除，而其散粒噪声无法扣除。设为关闭则不建模镜头辐射。</translation>
    </message>
    <message>
        <source>Lens Emissivity:</source>
        <translation>镜头发射率:</translation>
    </message>
    <message>
        <source>How much the optics emit in the detector&apos;s band. At its minimum it is derived as one minus each channel&apos;s lens transmission, which the channels must then carry.</source>
        <translation>光学系统在探测器波段内的发射率。取最小值时按 1 减去各通道的镜头透过率推导，此时各通道必须提供镜头透过率曲线。</translation>
    </message>
    <message>
        <source>Shutter:</source>
        <translation>快门:</translation>
    </message>
    <message>
        <source>Global exposes every pixel at once; rolling exposes row by row, which shears moving edges by the row delay.</source>
        <translation>全局快门所有像素同时曝光；卷帘快门逐行曝光，会以行延迟剪切运动边缘。</translation>
    </message>
    <message>
        <source>Row Delay:</source>
        <translation>行延迟:</translation>
    </message>
    <message>
        <source>Time between the starts of consecutive rows under a rolling shutter. The exposure of the last row starts this much later than the first.</source>
        <translation>卷帘快门下相邻行曝光开始的时间间隔。末行的曝光比首行晚开始这么久。</translation>
    </message>
    <message>
        <source>Exposure Time:</source>
        <translation>曝光时间:</translation>
    </message>
    <message>
        <source>How long the detector collects per frame. Longer gathers more signal and more dark current with it.</source>
        <translation>探测器每帧的收集时长。时间越长收集的信号越多，暗电流也随之增加。</translation>
    </message>
    <message>
        <source>Frame Period:</source>
        <translation>帧周期:</translation>
    </message>
    <message>
        <source>Time from one frame&apos;s exposure midpoint to the next; the reciprocal is the frame rate.</source>
        <translation>相邻两帧曝光中点之间的时间；其倒数为帧率。</translation>
    </message>
    <message>
        <source>Analog Gain:</source>
        <translation>模拟增益:</translation>
    </message>
    <message>
        <source>Gain applied before the converter. Multiplies signal and read noise together, so it does not add information -- it trades well depth for brightness.</source>
        <translation>转换前施加的增益。信号与读出噪声同时被放大，因此并不增加信息量——只是以阱深换取亮度。</translation>
    </message>
    <message>
        <source>Conversion Gain:</source>
        <translation>转换增益:</translation>
    </message>
    <message>
        <source>Electrons per digital number. Lower means finer steps, at the cost of clipping sooner.</source>
        <translation>每个数字量化单位对应的电子数。数值越小量化步长越细，但也更早截断。</translation>
    </message>
    <message>
        <source>Black Level:</source>
        <translation>黑电平:</translation>
    </message>
    <message>
        <source>Digital number the converter reports for a pixel that collected nothing. Everything below it clips to zero.</source>
        <translation>像素未收集任何电荷时转换器报告的数字值。低于它的值都被截断为零。</translation>
    </message>
    <message>
        <source>ADC Bits:</source>
        <translation>ADC 位数:</translation>
    </message>
    <message>
        <source>Bits out of the analogue-to-digital converter. Sets how finely the electron count is quantised.</source>
        <translation>模数转换输出的每像素位数。决定电子数被量化的精细程度。</translation>
    </message>
    <message>
        <source>Full Well:</source>
        <translation>满阱容量:</translation>
    </message>
    <message>
        <source>Electrons a pixel can hold before it saturates. Anything brighter clips to white.</source>
        <translation>像素饱和前可容纳的电子数。更亮的部分将被截断为白色。</translation>
    </message>
    <message>
        <source>Read Noise:</source>
        <translation>读出噪声:</translation>
    </message>
    <message>
        <source>Noise the readout electronics add per pixel, in electrons RMS. Independent of exposure -- it is what limits the darkest tones.</source>
        <translation>读出电路为每个像素引入的噪声，单位为电子均方根。与曝光无关，是暗部细节的极限所在。</translation>
    </message>
    <message>
        <source>Dark Current:</source>
        <translation>暗电流:</translation>
    </message>
    <message>
        <source>Electrons generated thermally per second with no light at all. Multiplied by the exposure time, and roughly doubles every 7 K.</source>
        <translation>完全无光时每秒热激发产生的电子数。与曝光时间相乘，温度每升高约 7 K 翻一倍。</translation>
    </message>
    <message>
        <source>PRNU Sigma:</source>
        <translation>PRNU 标准差:</translation>
    </message>
    <message>
        <source>Photo-Response Non-Uniformity: pixel-to-pixel spread in sensitivity, as a fraction. A fixed multiplicative pattern, visible in bright areas.</source>
        <translation>光响应非均匀性：像素间灵敏度的相对离散度。属于固定的乘性图案，在亮区可见。</translation>
    </message>
    <message>
        <source>DSNU Sigma:</source>
        <translation>DSNU 标准差:</translation>
    </message>
    <message>
        <source>Dark Signal Non-Uniformity: pixel-to-pixel spread in dark current, in electrons. A fixed additive pattern, visible in dark areas.</source>
        <translation type="vanished">暗信号非均匀性：像素间暗电流的离散度，单位为电子。属于固定的加性图案，在暗区可见。</translation>
    </message>
    <message>
        <source>NUC Residual:</source>
        <translation>NUC 残差:</translation>
    </message>
    <message>
        <source>Fraction of the fixed pattern the Non-Uniformity Correction leaves behind. 0 removes all of it, which no real calibration does.</source>
        <translation type="vanished">非均匀性校正后残留的固定图案比例。0 表示完全消除，实际标定无法做到。</translation>
    </message>
    <message>
        <source>Time Constant:</source>
        <translation>时间常数:</translation>
    </message>
    <message>
        <source>First-order thermal response time of a pixel. How long a bolometer takes to settle after the scene in front of it changes.</source>
        <translation>像素的一阶热响应时间。表示场景变化后微测辐射热计需要多久才能稳定。</translation>
    </message>
    <message>
        <source>Responsivity:</source>
        <translation>响应度:</translation>
    </message>
    <message>
        <source>Digital numbers out per watt of absorbed scene power. Sets the absolute scale of the thermal chain.</source>
        <translation>每瓦被吸收场景功率所对应的输出数字值。决定热链的绝对尺度。</translation>
    </message>
    <message>
        <source>Drift:</source>
        <translation>漂移:</translation>
    </message>
    <message>
        <source>Slow additive drift of the reported value, in DN per second. What makes a microbolometer wander between calibrations.</source>
        <translation>报告值的缓慢加性漂移，单位为 DN/s。正是它让非制冷探测器在两次标定之间缓慢游走。</translation>
    </message>
    <message>
        <source>NETD:</source>
        <translation>NETD:</translation>
    </message>
    <message>
        <source>Noise-equivalent temperature difference at the reference temperature, in millikelvin. Only meaningful with the reference temperature and optical condition the datasheet specifies.</source>
        <translation>参考温度下的噪声等效温差，单位为毫开尔文。只有连同厂家标明的参考温度与光学条件一起才有意义。</translation>
    </message>
    <message>
        <source>NETD Reference Temperature:</source>
        <translation>NETD 参考温度:</translation>
    </message>
    <message>
        <source>Scene temperature the NETD was quoted at. A NETD without its reference temperature attached means nothing.</source>
        <translation>厂家标称 NETD 时所对应的场景温度。没有参考温度的 NETD 没有意义。</translation>
    </message>
    <message>
        <source>Responsivity Nonuniformity:</source>
        <translation>响应率非均匀性:</translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in responsivity of the uncorrected array, as a fraction (one sigma). A fixed multiplicative pattern.</source>
        <translation>未校正阵列各像素间响应率的离散程度，以比例表示（一倍标准差）。一种固定的乘性图样。</translation>
    </message>
    <message>
        <source>Offset Nonuniformity:</source>
        <translation>偏置非均匀性:</translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in offset of the uncorrected array, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). A fixed additive pattern.</source>
        <translation>未校正阵列各像素间偏置的离散程度，以 NETD 参考温度下等效的场景温度差表示（一倍标准差）。一种固定的加性图样。</translation>
    </message>
    <message>
        <source>AE Target Luminance:</source>
        <translation>AE 目标亮度:</translation>
    </message>
    <message>
        <source>Mean display value the auto-exposure loop aims for, as a fraction of the well. The classic 18% grey-card value.</source>
        <translation>自动曝光回路瞄准的平均显示值，以满阱的分数表示。经典的 18% 灰卡取值。</translation>
    </message>
    <message>
        <source>AE Smoothing:</source>
        <translation>AE 平滑:</translation>
    </message>
    <message>
        <source>Fraction of the computed exposure correction applied per acquisition. Lower damps oscillation at the cost of slower convergence; 1 disables smoothing.</source>
        <translation>每次采集所施加的曝光修正比例。数值越小振荡越弱但收敛越慢；1 表示不平滑。</translation>
    </message>
    <message>
        <source>AE Min Exposure:</source>
        <translation>AE 最短曝光:</translation>
    </message>
    <message>
        <source>Shortest exposure the auto-exposure loop may request.</source>
        <translation>自动曝光回路可请求的最短曝光时间。</translation>
    </message>
    <message>
        <source>AE Max Exposure:</source>
        <translation>AE 最长曝光:</translation>
    </message>
    <message>
        <source>Longest exposure the auto-exposure loop may request.</source>
        <translation>自动曝光回路可请求的最长曝光时间。</translation>
    </message>
    <message>
        <source>AE Max Gain:</source>
        <translation>AE 最大增益:</translation>
    </message>
    <message>
        <source>Highest analog gain the auto-exposure loop may request.</source>
        <translation>自动曝光回路可请求的最高模拟增益。</translation>
    </message>
    <message>
        <source>White Balance R:</source>
        <translation>白平衡 R:</translation>
    </message>
    <message>
        <source>White Balance G:</source>
        <translation>白平衡 G:</translation>
    </message>
    <message>
        <source>White Balance B:</source>
        <translation>白平衡 B:</translation>
    </message>
    <message>
        <source>Per-channel gain applied before the colour transform. Auto white balance drives these when it is on.</source>
        <translation>色彩变换前按通道施加的增益。自动白平衡开启时由它驱动这三个值。</translation>
    </message>
    <message>
        <source>Temperature of the optics. A lens at room temperature emits in the infrared, and a cooled detector counts that emission as background photons -- signal it must subtract and shot noise it cannot. With cos^4 vignetting on, an off-axis pixel collects less of it, exactly as it collects less of the scene. Off leaves the lens out.</source>
        <translation>光学系统的温度。室温下的镜头会发出红外辐射，制冷探测器把这部分辐射计为背景光子——其信号必须扣除，而其散粒噪声无法扣除。开启 cos^4 渐晕时，离轴像元收到的镜头辐射会减少，与它收到的场景信号按同一比例减少。设为关闭则不建模镜头辐射。</translation>
    </message>
    <message>
        <source>Dark Signal Non-Uniformity: pixel-to-pixel spread in dark current, in electrons RMS at the reference exposure below. It grows with the exposure as the dark current does, and cannot sensibly exceed the mean dark charge. A pattern that does not grow with exposure is an offset: use Bias Sigma.</source>
        <translation>暗信号非均匀性：暗电流在像素间的离散，单位为电子 RMS，对应下方的参考曝光。它随曝光增长，与暗电流本身一样，且不应超过平均暗电荷。不随曝光变化的图样属于偏置：请使用偏置标准差。</translation>
    </message>
    <message>
        <source>DSNU Reference Exposure:</source>
        <translation>DSNU 参考曝光:</translation>
    </message>
    <message>
        <source>The exposure the DSNU above was measured at, as a datasheet quotes it. At any other exposure the DSNU is scaled by exposure / reference.</source>
        <translation>上方 DSNU 的测量曝光时间，即数据手册标注的条件。在其他曝光下，DSNU 按 曝光 / 参考曝光 缩放。</translation>
    </message>
    <message>
        <source>Bias Sigma:</source>
        <translation>偏置标准差:</translation>
    </message>
    <message>
        <source>Pixel-to-pixel spread in the readout offset, in DN (one sigma). A fixed additive pattern that does not change with exposure -- where a short-exposure datasheet DSNU usually belongs.</source>
        <translation>读出偏置在像素间的离散，单位为 DN（一倍标准差）。固定的加性图样，不随曝光变化——数据手册在短曝光下给出的 DSNU 通常应填在这里。</translation>
    </message>
    <message>
        <source>Column Gain Sigma:</source>
        <translation>列增益标准差:</translation>
    </message>
    <message>
        <source>Column-to-column spread in gain, as a fraction (one sigma): one value per readout column, shared by every pixel in it -- the striping a column amplifier leaves. 0 turns it off.</source>
        <translation>列与列之间的增益离散，以比例表示（一倍标准差）：每个读出列一个值，该列所有像素共用——这就是列放大器留下的条纹。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Column Offset Sigma:</source>
        <translation>列偏置标准差:</translation>
    </message>
    <message>
        <source>Column-to-column spread in offset, in electrons (one sigma), shared by every pixel in a column. 0 turns it off.</source>
        <translation>列与列之间的偏置离散，单位为电子（一倍标准差），同一列所有像素共用。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Row Gain Sigma:</source>
        <translation>行增益标准差:</translation>
    </message>
    <message>
        <source>Row-to-row spread in gain, as a fraction (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation>行与行之间的增益离散，以比例表示（一倍标准差），同一行所有像素共用。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Row Offset Sigma:</source>
        <translation>行偏置标准差:</translation>
    </message>
    <message>
        <source>Row-to-row spread in offset, in electrons (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation>行与行之间的偏置离散，单位为电子（一倍标准差），同一行所有像素共用。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Fraction of the fixed pattern a two-point Non-Uniformity Correction leaves behind -- every gain and offset deviation, per pixel, per column and per row. 1 is the uncorrected frame, 0 removes all of it, which no real calibration does. Calibration maps, when the config names them, replace this: they are the correction.</source>
        <translation>两点非均匀性校正（NUC）之后残留的固定图样比例——逐像素、逐列、逐行的每一项增益与偏置偏差都按此比例残留。1 等于未校正，0 表示全部去除，而真实的标定做不到这一点。若配置指定了校正图，则以校正图为准，本项不再起作用。</translation>
    </message>
    <message>
        <source>Column Responsivity Nonuniformity:</source>
        <translation>列响应率非均匀性:</translation>
    </message>
    <message>
        <source>Column-to-column spread in responsivity, as a fraction (one sigma), shared by every pixel in a column -- the striping that dominates an uncooled bolometer&apos;s residual pattern. 0 turns it off.</source>
        <translation>列与列之间的响应率离散，以比例表示（一倍标准差），同一列所有像素共用——非制冷微测辐射热计残余图样中最主要的就是这种条纹。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Column Offset Nonuniformity:</source>
        <translation>列偏置非均匀性:</translation>
    </message>
    <message>
        <source>Column-to-column spread in offset, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). 0 turns it off.</source>
        <translation>列与列之间的偏置离散，以其在 NETD 参考温度下相当的场景温度变化表示（一倍标准差）。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Row Responsivity Nonuniformity:</source>
        <translation>行响应率非均匀性:</translation>
    </message>
    <message>
        <source>Row-to-row spread in responsivity, as a fraction (one sigma), shared by every pixel in a row. 0 turns it off.</source>
        <translation>行与行之间的响应率离散，以比例表示（一倍标准差），同一行所有像素共用。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Row Offset Nonuniformity:</source>
        <translation>行偏置非均匀性:</translation>
    </message>
    <message>
        <source>Row-to-row spread in offset, stated as the scene temperature step it equals at the NETD reference temperature (one sigma). 0 turns it off.</source>
        <translation>行与行之间的偏置离散，以其在 NETD 参考温度下相当的场景温度变化表示（一倍标准差）。设为 0 即关闭。</translation>
    </message>
    <message>
        <source>Tone Gamma:</source>
        <translation>色调伽马:</translation>
    </message>
    <message>
        <source>Display transfer exponent applied in the ISP. 1 leaves the tone linear.</source>
        <translation>ISP 中施加的显示传递指数。1 表示保持线性。</translation>
    </message>
    <message>
        <source>Denoise Strength:</source>
        <translation>降噪强度:</translation>
    </message>
    <message>
        <source>How hard the ISP denoiser smooths. 0 leaves the image alone even with denoise on.</source>
        <translation>ISP 降噪的平滑力度。即使开启降噪，取 0 也不改变图像。</translation>
    </message>
    <message>
        <source>Sharpen Strength:</source>
        <translation>锐化强度:</translation>
    </message>
    <message>
        <source>How hard the ISP sharpening kernel works on edges. 0 leaves the image alone even with sharpen on.</source>
        <translation>ISP 锐化核对边缘的作用力度。即使开启锐化，取 0 也不改变图像。</translation>
    </message>
    <message>
        <source>Hue Offset:</source>
        <translation>色相偏移:</translation>
    </message>
    <message>
        <source>Rotation applied to the hue of the displayed image, in degrees. 0 leaves hue alone.</source>
        <translation>对显示图像色相施加的旋转，单位为度。0 表示不改变色相。</translation>
    </message>
    <message>
        <source>Saturation Scale:</source>
        <translation>饱和度缩放:</translation>
    </message>
    <message>
        <source>Multiplier on colour saturation. 0 gives a monochrome display; 1 leaves it alone.</source>
        <translation>颜色饱和度的乘数。0 得到单色显示；1 表示不改变。</translation>
    </message>
    <message>
        <source>Value Gamma:</source>
        <translation>明度伽马:</translation>
    </message>
    <message>
        <source>Exponent applied to the display value after tone mapping. 1 leaves it alone.</source>
        <translation>色调映射后作用于显示值的指数。1 表示不改变。</translation>
    </message>
    <message>
        <source>Noise Sigma:</source>
        <translation>噪声 Sigma:</translation>
    </message>
    <message>
        <source>Sigma of the empirical display noise stream, in display-value units. The pattern is keyed on the acquisition index, so the same acquisition always shows the same noise.</source>
        <translation>经验显示噪声流的标准差，以显示值为单位。噪声图样以采集序号为键，同一次采集始终呈现相同的噪声。</translation>
    </message>
    <message>
        <source>Drift Sigma:</source>
        <translation>漂移 Sigma:</translation>
    </message>
    <message>
        <source>Sigma of the empirical temporal drift stream, in display-value units. Slow frame-to-frame wander on top of the noise.</source>
        <translation>经验时间漂移流的标准差，以显示值为单位。叠加在噪声之上的缓慢帧间游移。</translation>
    </message>
    <message>
        <source>Tone:</source>
        <translation>色调算子:</translation>
    </message>
    <message>
        <source>Contrast operator for the infrared display. Linear AGC is globally monotone and safe to read values off; histogram equalize stretches the whole frame; CLAHE is tile-local and only for finding edges.</source>
        <translation>红外显示的对比度算子。线性 AGC 全局单调，可以放心读取数值；直方图均衡拉伸整帧；CLAHE 是分块局部的，只用于寻找边缘。</translation>
    </message>
    <message>
        <source>Palette:</source>
        <translation>调色板:</translation>
    </message>
    <message>
        <source>Colour map from display value to colour. Changes colour only, never contrast.</source>
        <translation>从显示值到颜色的色图。只改变颜色，绝不改变对比度。</translation>
    </message>
    <message>
        <source>What the camera is told the surface&apos;s emissivity is. 1 gives apparent temperature, which is what a campaign records when it will not assume one -- and which reads cold for any real surface.</source>
        <translation>相机采用的表面发射率。设为 1 可得到表观温度，适合不预设发射率的测量；真实表面会显得偏冷。</translation>
    </message>
    <message>
        <source>Fraction of the surface&apos;s radiation that survives the air between it and the lens. 1 removes the atmosphere from the model, which is right for a short measurement distance.</source>
        <translation>表面辐射穿过目标与镜头之间空气后保留的比例。设为 1 表示忽略大气，适合短距离测量。</translation>
    </message>
    <message>
        <source>Preview: camera simulation off</source>
        <translation>预览：相机模拟已关闭</translation>
    </message>
    <message>
        <source>Preview: RGB input approximation; device spectrum unavailable</source>
        <translation>预览：RGB 输入近似，无法恢复设备光谱响应</translation>
    </message>
    <message>
        <source>Preview: GPU spectral sampling, effective PSF, up to %1 exposure positions</source>
        <translation>预览：GPU 光谱采样、有效 PSF，最多 %1 个曝光时间位置</translation>
    </message>
    <message>
        <source>Effective band: %1–%2 nm</source>
        <translation>有效波段：%1–%2 nm</translation>
    </message>
    <message>
        <source>Effective band: not set by this device</source>
        <translation>有效波段：该设备未设定</translation>
    </message>
    <message>
        <source>hardware reference</source>
        <translation>硬件参考</translation>
    </message>
    <message>
        <source>calibrated</source>
        <translation>已标定</translation>
    </message>
    <message>
        <source>generic assumption</source>
        <translation>通用假设</translation>
    </message>
    <message>
        <source>Calibration status: %1</source>
        <translation>标定状态：%1</translation>
    </message>
    <message>
        <source>manufacturer</source>
        <translation>厂家数据</translation>
    </message>
    <message>
        <source>digitized</source>
        <translation>数字化</translation>
    </message>
    <message>
        <source>derived</source>
        <translation>推导</translation>
    </message>
    <message>
        <source>assumed</source>
        <translation>假设</translation>
    </message>
    <message>
        <source>other grades</source>
        <translation>其他等级</translation>
    </message>
    <message>
        <source>%1 parameters: %2</source>
        <translation>%1 个参数：%2</translation>
    </message>
    <message>
        <source>No provenance records — generic defaults.</source>
        <translation>无来源记录——通用默认值。</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <extracomment>%1 is a count, %2 the provenance grade it counts (&quot;3 manufacturer&quot;)</extracomment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Assumed Emissivity:</source>
        <translation>假定发射率：</translation>
    </message>
    <message>
        <source>What the camera is told the surface&amp;apos;s emissivity is. 1 gives apparent temperature, which is what a campaign records when it will not assume one -- and which reads cold for any real surface.</source>
        <translation type="vanished">告知相机的表面发射率。取 1 得到表观温度，即测量活动在不愿假定发射率时所记录的量——对任何真实表面它都会偏冷。</translation>
    </message>
    <message>
        <source>Reflected Temperature:</source>
        <translation>反射源温度:</translation>
    </message>
    <message>
        <source>Temperature of whatever the surface reflects, usually the sky. Ignored at emissivity 1, since a blackbody reflects nothing.</source>
        <translation>表面所反射之物的温度，通常是天空。发射率为 1 时忽略，因为黑体不反射。</translation>
    </message>
    <message>
        <source>Path Transmittance:</source>
        <translation>路径透过率:</translation>
    </message>
    <message>
        <source>Fraction of the surface&amp;apos;s radiation that survives the air between it and the lens. 1 removes the atmosphere from the model, which is right for a short measurement distance.</source>
        <translation type="vanished">表面辐射穿过它与镜头之间空气后残存的比例。取 1 即在模型中去掉大气，适用于近距离测量。</translation>
    </message>
    <message>
        <source>Path Temperature:</source>
        <translation>路径温度:</translation>
    </message>
    <message>
        <source>Temperature of that air. Used only when the transmittance is below 1.</source>
        <translation>该段空气的温度。仅在透过率小于 1 时使用。</translation>
    </message>
    <message>
        <source>Read Noise (DN):</source>
        <translation>读出噪声 (DN):</translation>
    </message>
    <message>
        <source>Noise the readout adds per pixel, in digital numbers RMS. Independent of scene power.</source>
        <translation>读出电路为每个像素引入的噪声，单位为数字值均方根。与场景功率无关。</translation>
    </message>
    <message>
        <source>Native Width:</source>
        <translation>原生宽度：</translation>
    </message>
    <message>
        <source>Native Height:</source>
        <translation>原生高度：</translation>
    </message>
    <message>
        <source>Lens Model:</source>
        <translation>镜头模型：</translation>
    </message>
    <message>
        <source>Use calibrated intrinsics</source>
        <translation>使用标定内参</translation>
    </message>
    <message>
        <source>Pinhole</source>
        <translation>理想透视</translation>
    </message>
    <message>
        <source>Radial / tangential</source>
        <translation>径向／切向畸变</translation>
    </message>
    <message>
        <source>Fisheye</source>
        <translation>鱼眼</translation>
    </message>
    <message>
        <source>fx (pixels):</source>
        <translation>fx（像素）：</translation>
    </message>
    <message>
        <source>fy (pixels):</source>
        <translation>fy（像素）：</translation>
    </message>
    <message>
        <source>Principal x:</source>
        <translation>主点 x：</translation>
    </message>
    <message>
        <source>Principal y:</source>
        <translation>主点 y：</translation>
    </message>
    <message>
        <source>k1:</source>
        <translation>k1：</translation>
    </message>
    <message>
        <source>k2:</source>
        <translation>k2：</translation>
    </message>
    <message>
        <source>p1 / fisheye k3:</source>
        <translation>p1／鱼眼 k3：</translation>
    </message>
    <message>
        <source>p2 / fisheye k4:</source>
        <translation>p2／鱼眼 k4：</translation>
    </message>
    <message>
        <source>k3 (radial):</source>
        <translation>k3（径向）：</translation>
    </message>
    <message>
        <source>Fisheye Half Angle:</source>
        <translation>鱼眼半视场角：</translation>
    </message>
    <message>
        <source>Physical sensor columns; independent of viewport resolution.</source>
        <translation>传感器原生列数，与视口分辨率独立。</translation>
    </message>
    <message>
        <source>Physical sensor rows; independent of viewport resolution.</source>
        <translation>传感器原生行数，与视口分辨率独立。</translation>
    </message>
    <message>
        <source>Projection used to generate native sensor rays.</source>
        <translation>生成原生传感器射线使用的投影模型。</translation>
    </message>
    <message>
        <source>Top-left image coordinates; pixel centres use a half-pixel offset.</source>
        <translation>图像左上角坐标；像素中心带半像素偏移。</translation>
    </message>
    <message>
        <source>Dimensionless coefficient in the selected lens model.</source>
        <translation>所选镜头模型的无量纲系数。</translation>
    </message>
    <message>
        <source>Maximum valid angle from the forward axis.</source>
        <translation>相对前向轴的最大有效角度。</translation>
    </message>
</context>
<context>
    <name>SequenceRenderDialog</name>
    <message>
        <source>Render Sequence</source>
        <translation>渲染序列</translation>
    </message>
    <message>
        <source>One scene, one frame per step. Each frame overrides a material&apos;s temperature and its own output file; everything else is the document as it stands.</source>
        <translation>同一场景，每一步渲染一帧。每帧覆盖某个材质的温度与自己的输出文件，其余部分保持当前文档不变。</translation>
    </message>
    <message>
        <source>Sweep</source>
        <translation>扫描</translation>
    </message>
    <message>
        <source>Material:</source>
        <translation>材质：</translation>
    </message>
    <message>
        <source>From:</source>
        <translation>起始：</translation>
    </message>
    <message>
        <source>To:</source>
        <translation>终止：</translation>
    </message>
    <message>
        <source>Frames:</source>
        <translation>帧数：</translation>
    </message>
    <message>
        <source>Samples per frame:</source>
        <translation>每帧采样数：</translation>
    </message>
    <message>
        <source>Samples per frame. Every frame is traced to completion, so this multiplies by the frame count.</source>
        <translation>每帧的采样数。每帧都要追踪到收敛，因此总开销是它乘以帧数。</translation>
    </message>
    <message>
        <source>Output</source>
        <translation>输出</translation>
    </message>
    <message>
        <source>Directory:</source>
        <translation>目录：</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>文件名：</translation>
    </message>
    <message>
        <source>{index} is the frame number, zero padded; {temperature} is its temperature in kelvin, rounded.</source>
        <translation>{index} 为补零的帧号；{temperature} 为该帧温度（开尔文，取整）。</translation>
    </message>
    <message>
        <source>Render every Nth scene tick. Thermal motion follows scene time; camera acquisitions follow the device frame period independently.</source>
        <translation>每隔 N 个场景时间刻导出一帧。热运动跟随场景时间；相机采集独立地按设备帧周期进行。</translation>
    </message>
    <message>
        <source>Export Manifest...</source>
        <translation>导出清单...</translation>
    </message>
    <message>
        <source>Write this sequence as a batch manifest the command line renders, for a run long enough to want a machine of its own.</source>
        <translation type="vanished">把该序列写成命令行可渲染的批处理清单，适合长到需要单独一台机器去跑的任务。</translation>
    </message>
    <message>
        <source>Render</source>
        <translation>渲染</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>...</source>
        <translation type="vanished">...</translation>
    </message>
    <message>
        <source> K</source>
        <translation type="vanished"> K</translation>
    </message>
    <message>
        <source>Material temperature sweep</source>
        <translation>材质温度扫描</translation>
    </message>
    <message>
        <source>Timeline</source>
        <translation>时间轴</translation>
    </message>
    <message>
        <source>This document declares no [timeline], so there are no ticks to render.</source>
        <translation>本文档没有声明 [timeline]，因此没有可渲染的时间刻。</translation>
    </message>
    <message>
        <source>Vary:</source>
        <translation>变化量：</translation>
    </message>
    <message>
        <source>From tick:</source>
        <translation>起始时间刻：</translation>
    </message>
    <message>
        <source>To tick:</source>
        <translation>结束时间刻：</translation>
    </message>
    <message>
        <source>Render every Nth tick. The clock still passes through the ones in between -- the thermal trajectory is stepped, not skipped.</source>
        <translation type="vanished">每 N 个时间刻渲染一帧。中间的时间刻时钟仍会走过——热学轨迹是逐步推进的，不是跳过的。</translation>
    </message>
    <message>
        <source>Every:</source>
        <translation>每隔：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览……</translation>
    </message>
    <message>
        <source>Write this sequence as a batch manifest the command line renders, for a run long enough to want a machine of its own. The manifest names a configuration file on disk, so edits not yet saved are not in it.</source>
        <translation>将此序列写成命令行可渲染的批处理清单，适合需要单独一台机器来跑的长任务。清单引用的是磁盘上的配置文件，因此尚未保存的修改不会包含在内。</translation>
    </message>
    <message>
        <source>One scene, one frame per tick. The clock moves between frames; everything else is the document as it stands.</source>
        <translation>同一场景，每个时间刻一帧。帧与帧之间时钟前进；其余内容均为文档当前状态。</translation>
    </message>
    <message>
        <source>{tick} is the scene tick, zero padded; {time_s} is its time in seconds; {index} is the frame number.</source>
        <translation>{tick} 为场景时间刻（补零）；{time_s} 为其时间（秒）；{index} 为帧序号。</translation>
    </message>
    <message>
        <source>Stopping after this frame, then closing...</source>
        <translation>将在本帧完成后停止并关闭……</translation>
    </message>
    <message>
        <source>the renderer returned an empty frame</source>
        <translation>渲染器返回了空帧</translation>
    </message>
    <message>
        <source>The renderer did not return export metadata.</source>
        <translation>渲染器未返回导出元数据。</translation>
    </message>
    <message>
        <source>could not write %1</source>
        <translation>无法写入 %1</translation>
    </message>
    <message>
        <source>%1 — tick %2, %3 s</source>
        <translation>%1 — 时间刻 %2，%3 s</translation>
    </message>
    <message>
        <source>That tick range is empty.</source>
        <translation>该时间刻区间为空。</translation>
    </message>
    <message>
        <source>%1 frames at %2 samples each, on one device.</source>
        <translation type="vanished">%1 帧，每帧 %2 采样，在同一台设备上完成。</translation>
    </message>
    <message>
        <source>The open scene has no materials to sweep.</source>
        <translation>当前场景没有可供扫描的材质。</translation>
    </message>
    <message>
        <source>%1 frames at %2 samples each.</source>
        <translation type="vanished">%1 帧，每帧 %2 个采样。</translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) at %1 samples each, on one device.</source>
        <translation>
            <numerusform>%n 帧，每帧 %1 个采样，在同一设备上渲染。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 — %2 K</source>
        <translation>%1 — %2 K</translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) at %1 samples each.</source>
        <translation>
            <numerusform>%n 帧，每帧 %1 个采样。</numerusform>
        </translation>
    </message>
    <message>
        <source>Sequence Output Directory</source>
        <translation>序列输出目录</translation>
    </message>
    <message>
        <source>Export Batch Manifest</source>
        <translation>导出批处理清单</translation>
    </message>
    <message>
        <source>Manifest (*.txt);;All files (*)</source>
        <translation>清单 (*.txt);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Which configuration should the manifest name?</source>
        <translation>清单应当引用哪个配置文件？</translation>
    </message>
    <message>
        <source>Scene configuration (*.toml)</source>
        <translation>场景配置 (*.toml)</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <source>Cannot write %1</source>
        <translation>无法写入 %1</translation>
    </message>
    <message>
        <source>Manifest written to %1</source>
        <translation>清单已写入 %1</translation>
    </message>
    <message>
        <source>Stopping after this frame...</source>
        <translation>将在本帧结束后停止...</translation>
    </message>
    <message>
        <source>Sequence Failed</source>
        <translation>序列渲染失败</translation>
    </message>
    <message>
        <source>The open document could not be written as TOML.</source>
        <translation>当前文档无法写成 TOML。</translation>
    </message>
    <message>
        <source>Frame %1 of %2...</source>
        <translation>第 %1 / %2 帧...</translation>
    </message>
    <message>
        <source>Frame %1 is not valid TOML: %2</source>
        <translation>第 %1 帧不是合法 TOML：%2</translation>
    </message>
    <message>
        <source>Frame %1: %2</source>
        <translation>第 %1 帧：%2</translation>
    </message>
    <message>
        <source>Frame %1 failed: %2</source>
        <translation>第 %1 帧失败：%2</translation>
    </message>
    <message>
        <source>Stopped after %1 of %2 frames.</source>
        <translation>已在 %2 帧中完成 %1 帧后停止。</translation>
    </message>
    <message numerus="yes">
        <source>%n frame(s) written.</source>
        <translation>
            <numerusform>已写出 %n 帧。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 frames written.</source>
        <translation type="vanished">已写出 %1 帧。</translation>
    </message>
    <message>
        <source>The document is not valid TOML: %1</source>
        <translation>文档不是有效的 TOML：%1</translation>
    </message>
    <message>
        <source>Tick %1: %2</source>
        <translation>时间刻 %1：%2</translation>
    </message>
    <message>
        <source>The sequence failed: %1</source>
        <translation>序列渲染失败：%1</translation>
    </message>
</context>
<context>
    <name>SpectralConfigPanel</name>
    <message>
        <source>Spectral Mode</source>
        <translation>光谱模式</translation>
    </message>
    <message>
        <source>Wavelength:</source>
        <translation>波长：</translation>
    </message>
    <message>
        <source>Spectral</source>
        <translation>光谱</translation>
    </message>
    <message>
        <source> nm</source>
        <translation> nm</translation>
    </message>
    <message>
        <source>Hyperspectral Range</source>
        <translation type="vanished">高光谱范围</translation>
    </message>
    <message>
        <source>Hyperspectral Cube Range</source>
        <translation>高光谱立方体范围</translation>
    </message>
    <message>
        <source>The band grid File ▸ Render Hyperspectral Cube starts from, saved with the document. The viewport does not use it.</source>
        <translation>“文件 ▸ 渲染高光谱立方体”默认使用的波段网格，随文档保存。视口不使用它。</translation>
    </message>
    <message>
        <source>Min λ:</source>
        <translation>最小 λ：</translation>
    </message>
    <message>
        <source>Max λ:</source>
        <translation>最大 λ：</translation>
    </message>
    <message>
        <source>Δλ:</source>
        <translation>Δλ：</translation>
    </message>
    <message>
        <source>Bands:</source>
        <translation>波段数：</translation>
    </message>
    <message>
        <source>Preview mode: rendering from RGB-averaged spectral albedo.
Not suitable for quantitative analysis. Load measured spectral materials for accurate infrared work.</source>
        <translation>预览模式：使用 RGB 平均得到的光谱反照率渲染。
不适合定量分析。若需准确的红外结果，请载入实测光谱材质。</translation>
    </message>
    <message numerus="yes">
        <source>%n band(s)</source>
        <translation>
            <numerusform>%n 个波段</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SpectralLibraryPanel</name>
    <message>
        <source>%1
Database: %2
Coverage — %3</source>
        <translation>%1
数据库：%2
覆盖度 — %3</translation>
    </message>
    <message>
        <source>Material</source>
        <translation>材质</translation>
    </message>
    <message>
        <source>Database</source>
        <translation>数据库</translation>
    </message>
    <message>
        <source>Category</source>
        <translation>类别</translation>
    </message>
    <message>
        <source>Coverage</source>
        <translation>覆盖度</translation>
    </message>
    <message>
        <source>The spectral databases are installed but contain no entries.</source>
        <translation>光谱数据库已安装，但其中没有条目。</translation>
    </message>
    <message>
        <source>Could not read the spectral databases: %1</source>
        <translation>无法读取光谱数据库：%1</translation>
    </message>
    <message>
        <source>Spectral Library</source>
        <translation>光谱库</translation>
    </message>
    <message numerus="yes">
        <source>Search %n material(s)...</source>
        <translation>
            <numerusform>搜索 %n 种材质……</numerusform>
        </translation>
    </message>
    <message>
        <source>All databases</source>
        <translation>全部数据库</translation>
    </message>
    <message>
        <source>Reflectance preview</source>
        <translation>反射率预览</translation>
    </message>
    <message>
        <source>Band:</source>
        <translation>波段：</translation>
    </message>
    <message>
        <source>Reflectance</source>
        <translation>反射率</translation>
    </message>
    <message>
        <source>Select a material to preview its measured spectrum.</source>
        <translation>选择一个材质以预览其实测光谱。</translation>
    </message>
    <message>
        <source>Assign to Material</source>
        <translation>指派到材质</translation>
    </message>
    <message>
        <source>Replaces the material&apos;s colour with this measured spectrum, and any endmembers already bound. Undoable, and written to the configuration on save.</source>
        <translation>用这条实测光谱替换材质的颜色，以及已绑定的全部端元。可撤销，并在保存时写入配置。</translation>
    </message>
    <message>
        <source>Endmembers</source>
        <translation>端元</translation>
    </message>
    <message>
        <source>Add Endmember</source>
        <translation>添加端元</translation>
    </message>
    <message>
        <source>Adds this spectrum alongside the ones already bound. The surface then renders as a mixture of them, in proportions read out of its base-colour texture -- which is how a measured material keeps its texture instead of rendering as one flat reflectance.</source>
        <translation>在已绑定的光谱之外再加上这一条。表面随后渲染为它们的混合，各自的比例由基色贴图逐像素解算得出——实测材质正是这样保留住自己的纹理，而不是渲染成一片均一的反射率。</translation>
    </message>
    <message>
        <source>Remove Endmember</source>
        <translation>移除端元</translation>
    </message>
    <message>
        <source>%1. %2</source>
        <translation>%1. %2</translation>
    </message>
    <message>
        <source>None -- this material renders from its colour</source>
        <translation>无——该材质按自身颜色渲染</translation>
    </message>
    <message>
        <source>Select a material in the scene to assign to.</source>
        <translation>请在场景中选择要指派的材质。</translation>
    </message>
    <message numerus="yes">
        <source>Assigning to: %1 (at the limit of %n endmember(s))</source>
        <translation>
            <numerusform>指派到：%1（已达 %n 个端元的上限）</numerusform>
        </translation>
    </message>
    <message>
        <source>Assigning to: %1</source>
        <translation>指派目标：%1</translation>
    </message>
    <message numerus="yes">
        <source>%n material(s) shown</source>
        <translation>
            <numerusform>显示 %n 种材质</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SpectralMaterialGenPanel</name>
    <message>
        <source>Material Type</source>
        <translation>材质类型</translation>
    </message>
    <message>
        <source>Type:</source>
        <translation>类型:</translation>
    </message>
    <message>
        <source>Conductor</source>
        <translation>导体</translation>
    </message>
    <message>
        <source>Spectral Material Generator</source>
        <translation>光谱材质生成器</translation>
    </message>
    <message>
        <source>Material %1</source>
        <translation>材质 %1</translation>
    </message>
    <message>
        <source>Auto IR Generation (SpectraForge)</source>
        <translation>自动红外生成（SpectraForge）</translation>
    </message>
    <message>
        <source>Current Material</source>
        <translation>当前材质</translation>
    </message>
    <message>
        <source>All Materials</source>
        <translation>全部材质</translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation>方式：</translation>
    </message>
    <message>
        <source>K-means cluster count for texture color analysis</source>
        <translation>纹理颜色分析所用的 K-means 聚类数</translation>
    </message>
    <message>
        <source>Clusters (K):</source>
        <translation>聚类数 (K)：</translation>
    </message>
    <message>
        <source>Overwrite existing IR data</source>
        <translation>覆盖已有的红外数据</translation>
    </message>
    <message>
        <source>Generate IR Materials</source>
        <translation>生成红外材质</translation>
    </message>
    <message>
        <source>Results will appear here...</source>
        <translation>结果将显示在这里...</translation>
    </message>
    <message>
        <source>Dielectric</source>
        <translation>介质</translation>
    </message>
    <message>
        <source>Semiconductor</source>
        <translation>半导体</translation>
    </message>
    <message>
        <source>Roughness:</source>
        <translation>粗糙度:</translation>
    </message>
    <message>
        <source>Wavelength Range</source>
        <translation>波长范围</translation>
    </message>
    <message>
        <source>Output Steps:</source>
        <translation>输出步数:</translation>
    </message>
    <message>
        <source> nm</source>
        <translation> nm</translation>
    </message>
    <message>
        <source>Start must be below End, and Output Steps at least 2, for a curve to be generated.</source>
        <translation type="vanished">起始波长须小于终止波长，且输出步数不少于 2，才能生成曲线。</translation>
    </message>
    <message>
        <source>Anchor Points</source>
        <translation>锚点</translation>
    </message>
    <message>
        <source>Add Point</source>
        <translation>添加锚点</translation>
    </message>
    <message>
        <source>Remove Point</source>
        <translation>删除锚点</translation>
    </message>
    <message>
        <source>Load CSV</source>
        <translation type="vanished">加载 CSV</translation>
    </message>
    <message>
        <source>Load YAML</source>
        <translation type="vanished">加载 YAML</translation>
    </message>
    <message>
        <source>Interpolation:</source>
        <translation>插值方法:</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>线性</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <source>Target material:</source>
        <translation>目标材质：</translation>
    </message>
    <message>
        <source>Give the target the curves above, with this roughness and metallic. Everything else about the material is kept.</source>
        <translation>将上方曲线及此处的粗糙度、金属度赋给目标材质，材质的其他属性保持不变。</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>预览</translation>
    </message>
    <message>
        <source>Spectral Curves</source>
        <translation>光谱曲线</translation>
    </message>
    <message>
        <source>No scene loaded or no materials in scene.</source>
        <translation>尚未加载场景，或场景中没有材质。</translation>
    </message>
    <message>
        <source>No material selected. Select a material in the Scene Tree first.</source>
        <translation>尚未选择材质。请先在场景树中选择一种材质。</translation>
    </message>
    <message>
        <source>Material[%1] &apos;%2&apos; already has IR data, skipped.</source>
        <translation>材质[%1]“%2”已有红外数据，已跳过。</translation>
    </message>
    <message>
        <source>Material[%1] &apos;%2&apos; -&gt; IR generated (T=%3 K)</source>
        <translation>材质[%1]“%2” → 已生成红外数据（T=%3 K）</translation>
    </message>
    <message>
        <source>Failed to process material[%1]</source>
        <translation>处理材质[%1] 失败</translation>
    </message>
    <message>
        <source>Processed: %1/%2, Skipped: %3</source>
        <translation>已处理：%1/%2，已跳过：%3</translation>
    </message>
    <message>
        <source>Replace Anchor Points?</source>
        <translation>替换锚点？</translation>
    </message>
    <message>
        <source>Choosing a material type replaces the anchor points with its preset. Replace the points in the table?</source>
        <translation>选择材质类型会用其预设替换锚点。要替换表格中的锚点吗？</translation>
    </message>
    <message>
        <source>Wavelength (nm)</source>
        <translation>波长 (nm)</translation>
    </message>
    <message>
        <source>Actions</source>
        <translation type="vanished">操作</translation>
    </message>
    <message>
        <source> K</source>
        <translation> K</translation>
    </message>
    <message>
        <source>Start:</source>
        <translation>起始：</translation>
    </message>
    <message>
        <source>End:</source>
        <translation>终止：</translation>
    </message>
    <message>
        <source>Save CSV</source>
        <translation type="vanished">保存 CSV</translation>
    </message>
    <message>
        <source>Target Material Index:</source>
        <translation type="vanished">目标材质索引:</translation>
    </message>
    <message>
        <source>Apply to Material</source>
        <translation>应用到材质</translation>
    </message>
    <message>
        <source>Load Spectral CSV</source>
        <translation>加载光谱 CSV</translation>
    </message>
    <message>
        <source>CSV Files (*.csv);;All Files (*)</source>
        <translation>CSV 文件 (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Cannot open file: %1</source>
        <translation>无法打开文件：%1</translation>
    </message>
    <message>
        <source>Save Spectral CSV</source>
        <translation>保存光谱 CSV</translation>
    </message>
    <message>
        <source>Cannot write file: %1</source>
        <translation>无法写入文件：%1</translation>
    </message>
    <message>
        <source>Load RefractiveIndex.info YAML</source>
        <translation>加载 RefractiveIndex.info YAML</translation>
    </message>
    <message>
        <source>YAML Files (*.yml *.yaml);;All Files (*)</source>
        <translation>YAML 文件 (*.yml *.yaml);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>Surface temperature assigned to the materials generated from each cluster</source>
        <translation>赋给各聚类所生成材质的表面温度</translation>
    </message>
    <message>
        <source>Cluster temperature:</source>
        <translation>聚类温度：</translation>
    </message>
    <message>
        <source>Start must be below End for a curve to be generated.</source>
        <translation>起始波长须小于终止波长，才能生成曲线。</translation>
    </message>
    <message>
        <source>Load CSV...</source>
        <translation>加载 CSV……</translation>
    </message>
    <message>
        <source>Load YAML...</source>
        <translation>加载 YAML……</translation>
    </message>
    <message>
        <source>Save CSV...</source>
        <translation>保存 CSV……</translation>
    </message>
    <message>
        <source>Info</source>
        <translation>提示</translation>
    </message>
    <message>
        <source>No data to save. Add anchor points first.</source>
        <translation>没有数据可保存，请先添加锚点。</translation>
    </message>
    <message>
        <source>Failed to load YAML: %1</source>
        <translation>加载 YAML 失败：%1</translation>
    </message>
    <message>
        <source>YAML file contains no spectral data.</source>
        <translation>该 YAML 文件不含光谱数据。</translation>
    </message>
    <message>
        <source>No interpolated data. Add anchor points first.</source>
        <translation>没有插值数据，请先添加锚点。</translation>
    </message>
</context>
<context>
    <name>ThemeManager</name>
    <message>
        <source>Blender Dark</source>
        <translation>Blender 深色</translation>
    </message>
    <message>
        <source>macOS</source>
        <translation>macOS 原生</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>经典</translation>
    </message>
    <message>
        <source>Windows 11</source>
        <translation>Windows 11</translation>
    </message>
    <message>
        <source>Windows XP</source>
        <translation>Windows XP</translation>
    </message>
    <message>
        <source>Windows 7</source>
        <translation>Windows 7</translation>
    </message>
    <message>
        <source>Neutral Grey</source>
        <translation>中性灰</translation>
    </message>
    <message>
        <source>High Contrast</source>
        <translation>高对比度</translation>
    </message>
    <message>
        <source>Solarized Light</source>
        <translation>Solarized 浅色</translation>
    </message>
    <message>
        <source>Green Phosphor</source>
        <translation>绿色荧光</translation>
    </message>
    <message>
        <source>Print Friendly</source>
        <translation>打印友好</translation>
    </message>
</context>
<context>
    <name>ThermalPanel</name>
    <message>
        <source>Thermal Solve</source>
        <translation>热求解</translation>
    </message>
    <message>
        <source>Enable thermal solve</source>
        <translation>启用热求解</translation>
    </message>
    <message>
        <source>Time-varying air temperature, irradiance, sun position and sky temperature, as CSV. Empty means the constant values above. Under the NN atmosphere the network replaces the file&apos;s sky column, unless a sky is stated, and -- with a solar LUT that has an extraterrestrial column -- its direct and diffuse columns too, evaluated at each row&apos;s air temperature and humidity.</source>
        <translation>随时间变化的大气温度、辐照度、太阳位置与天空温度（CSV 格式）。留空则使用上方的常数值。启用 NN 大气时，除非已明确给定天空，网络会替换文件中的天空温度列；若太阳光谱 LUT 带有大气层外辐照度列，直射与漫射两列也一并替换，均按每一行的大气温度与湿度计算。</translation>
    </message>
    <message>
        <source>Time of Day</source>
        <translation>时刻</translation>
    </message>
    <message>
        <source>Time of Day — following the timeline (%1 h)</source>
        <translation>时刻 —— 跟随时间轴（%1 h）</translation>
    </message>
    <message>
        <source>Hour at timeline start</source>
        <translation type="vanished">时间轴起点的时刻</translation>
    </message>
    <message>
        <source>With a [timeline], this is the hour the clock starts at. Which hour is being rendered comes from the transport.</source>
        <translation>存在 [timeline] 时，这里是时钟起点的小时数；实际渲染的是哪一小时由走带决定。</translation>
    </message>
    <message>
        <source>Simulation time</source>
        <translation type="vanished">模拟时间</translation>
    </message>
    <message>
        <source>Solver Parameters</source>
        <translation>求解器参数</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation type="vanished">起始时间</translation>
    </message>
    <message>
        <source>Timestep</source>
        <translation type="vanished">时间步长</translation>
    </message>
    <message>
        <source>Layers</source>
        <translation type="vanished">层数</translation>
    </message>
    <message>
        <source>Initial condition</source>
        <translation type="vanished">初始条件</translation>
    </message>
    <message>
        <source>Initial temperature</source>
        <translation type="vanished">初始温度</translation>
    </message>
    <message>
        <source>Solar irradiance</source>
        <translation type="vanished">太阳辐照度</translation>
    </message>
    <message>
        <source>Diffuse irradiance</source>
        <translation type="vanished">漫射辐照度</translation>
    </message>
    <message>
        <source>Sunlight arriving from the sky dome rather than from the disc. Under overcast it is the whole of it.</source>
        <translation>从整个天穹而非日面到达的阳光。阴天时全部日照都来自这一项。</translation>
    </message>
    <message>
        <source>Exchange rays</source>
        <translation type="vanished">交换光线数</translation>
    </message>
    <message>
        <source>Exchange top-K</source>
        <translation type="vanished">交换 top-K</translation>
    </message>
    <message>
        <source>Checkpoint stride</source>
        <translation type="vanished">检查点间距</translation>
    </message>
    <message>
        <source>Forcing file</source>
        <translation type="vanished">强迫文件</translation>
    </message>
    <message>
        <source>Shadow-edge correction</source>
        <translation>阴影边缘修正</translation>
    </message>
    <message>
        <source>Carry dT/dv through the trajectory, so a shading pass resolves a shadow edge inside a triangle rather than at its border. Off gives one temperature per triangle, which is what the correction has to be measured against.</source>
        <translation>沿轨迹携带 dT/dv，使着色阶段能在三角形内部而非其边界上解出阴影边缘。关闭时每个三角形只有一个温度，而这正是该修正需要比对的对象。</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <source>What if</source>
        <translation>假设</translation>
    </message>
    <message>
        <source>Convection h</source>
        <translation>对流系数 h</translation>
    </message>
    <message>
        <source>Emissivity</source>
        <translation>发射率</translation>
    </message>
    <message>
        <source>Solar absorptivity</source>
        <translation>太阳吸收率</translation>
    </message>
    <message>
        <source>Conductivity</source>
        <translation>导热系数</translation>
    </message>
    <message>
        <source>Heat capacity</source>
        <translation>热容</translation>
    </message>
    <message>
        <source>Probe</source>
        <translation>探针</translation>
    </message>
    <message>
        <source>Click a surface in the viewport.</source>
        <translation>在视口中点选一个表面。</translation>
    </message>
    <message>
        <source>%1% of the parameter, added as a first-order correction. Exact for a small step; a linearisation for a large one.</source>
        <translation>该参数的 %1%，以一阶修正的形式叠加。步长小则精确，步长大则只是线性化。</translation>
    </message>
    <message>
        <source>Click a surface to see its day and what heated it.</source>
        <translation>点选一个表面，查看它一天的温度以及是什么加热了它。</translation>
    </message>
    <message>
        <source>Elements: %1 (%2 solved)</source>
        <translation>单元: %1（%2 已求解）</translation>
    </message>
    <message>
        <source>Start time:</source>
        <translation>起始时间：</translation>
    </message>
    <message>
        <source>The hour of the simulated day the run starts stepping from. Rendering a later hour costs the stepping in between.</source>
        <translation>模拟日中开始步进的时刻。渲染更晚的时刻需要付出中间步进的代价。</translation>
    </message>
    <message>
        <source>Timestep:</source>
        <translation>时间步长：</translation>
    </message>
    <message>
        <source>Simulated seconds per solver step.</source>
        <translation>每个求解步对应的模拟秒数。</translation>
    </message>
    <message>
        <source>Layers:</source>
        <translation>层数：</translation>
    </message>
    <message>
        <source>Nodes through the depth of each surface&apos;s column. More resolves a steeper gradient below the surface, at a proportional cost.</source>
        <translation>每个表面柱沿深度方向的节点数。越多越能分辨表面以下陡峭的温度梯度，代价成比例增加。</translation>
    </message>
    <message>
        <source>Initial condition:</source>
        <translation>初始条件：</translation>
    </message>
    <message>
        <source>Steady</source>
        <translation>稳态</translation>
    </message>
    <message>
        <source>Uniform</source>
        <translation>均匀</translation>
    </message>
    <message>
        <source>Steady starts from the temperature each surface would settle at under the starting forcing. Uniform starts every node at the initial temperature below.</source>
        <translation>稳态：从每个表面在初始强迫下会达到的平衡温度开始。均匀：所有节点从下方的初始温度开始。</translation>
    </message>
    <message>
        <source>Initial object temperature:</source>
        <translation>初始物体温度：</translation>
    </message>
    <message>
        <source>Where every node starts when the initial condition is Uniform. Steady does not read it.</source>
        <translation>初始条件为“均匀”时所有节点的起始温度。“稳态”不读取此值。</translation>
    </message>
    <message>
        <source>Solar irradiance:</source>
        <translation>太阳辐照度：</translation>
    </message>
    <message>
        <source>Direct normal irradiance, used when no forcing file is given. A clear noon is around 900 W/m².</source>
        <translation>法向直射辐照度，未指定强迫文件时使用。晴天正午约为 900 W/m²。</translation>
    </message>
    <message>
        <source>Diffuse irradiance:</source>
        <translation>漫射辐照度：</translation>
    </message>
    <message>
        <source>Exchange rays:</source>
        <translation>交换光线数：</translation>
    </message>
    <message>
        <source>Rays per element for the view-factor precompute: how surfaces see and heat each other. More is less noise and a slower precompute.</source>
        <translation>视角因子预计算中每个单元发射的光线数，决定表面之间如何相互可见与加热。越多噪声越小，预计算越慢。</translation>
    </message>
    <message>
        <source>Exchange top-K:</source>
        <translation>交换 top-K：</translation>
    </message>
    <message>
        <source>How many of each element&apos;s strongest view-factor entries to keep. A row past the top few is mostly noise.</source>
        <translation>每个单元保留多少个最强的视角因子项。排在前几项之后的大多是噪声。</translation>
    </message>
    <message>
        <source>Checkpoint stride:</source>
        <translation>检查点间距：</translation>
    </message>
    <message>
        <source>How often the trajectory stores a full state, in simulated hours. Shorter is more memory and a cheaper scrub.</source>
        <translation>轨迹多久保存一次完整状态（以模拟小时计）。间距越短，内存占用越多，拖动时间越快。</translation>
    </message>
    <message>
        <source>Forcing file:</source>
        <translation>强迫文件：</translation>
    </message>
    <message>
        <source>Choose a forcing CSV</source>
        <translation>选择强迫数据 CSV</translation>
    </message>
    <message>
        <source>Time-varying air temperature, irradiance, sun position and sky temperature, as CSV. Empty means the constant values above.</source>
        <translation type="vanished">随时间变化的大气温度、辐照度、太阳位置与天空温度（CSV 格式）。留空则使用上方的常数值。</translation>
    </message>
    <message>
        <source>Hour at timeline start:</source>
        <translation>时间轴起点的时刻：</translation>
    </message>
    <message>
        <source>Rendered hour:</source>
        <translation>渲染时刻：</translation>
    </message>
    <message>
        <source>The hour of the simulated day shown in the viewport. The solve steps to it from the start time under Solver Parameters.</source>
        <translation>视口中显示的模拟日时刻。求解从“求解器参数”中的起始时间步进到该时刻。</translation>
    </message>
    <message>
        <source>Not solved yet.</source>
        <translation>尚未求解。</translation>
    </message>
    <message>
        <source>Surface temperature: %1 – %2 K (mean %3 K)</source>
        <translation>表面温度: %1 – %2 K（均值 %3 K）</translation>
    </message>
    <message>
        <source>Surface temperature: —</source>
        <translation>表面温度: —</translation>
    </message>
    <message>
        <source>Steps: %1, checkpoints: %2</source>
        <translation>步数: %1，检查点: %2</translation>
    </message>
    <message>
        <source>Exchange: %1 entries (%2 runs), %3 sun samples</source>
        <translation>换热：%1 项（运行 %2 次），%3 个太阳采样</translation>
    </message>
    <message>
        <source>Stepper: %1</source>
        <translation>步进器: %1</translation>
    </message>
    <message>
        <source>Solver error: %1</source>
        <translation>求解器错误：%1</translation>
    </message>
    <message>
        <source>Off. Move the slider to see what changing this parameter would do, before the solve is asked to do it.</source>
        <translation>已关闭。拖动滑块，可在求解器给出结果之前先看到改动该参数会带来什么。</translation>
    </message>
    <message>
        <source>%1%2% of the parameter, added as a first-order correction. Exact for a small step; a linearisation for a large one.</source>
        <translation type="vanished">该参数的 %1%2%，以一阶修正的形式叠加。步长小则精确，步长大则只是线性化。</translation>
    </message>
    <message>
        <source>Element %1: nothing to show.</source>
        <translation>单元 %1：无可显示的内容。</translation>
    </message>
    <message>
        <source>Element %1, %2 to %3 K over the day.</source>
        <translation>单元 %1，全天 %2 至 %3 K。</translation>
    </message>
    <message>
        <source>Select Forcing CSV</source>
        <translation>选择强迫 CSV</translation>
    </message>
    <message>
        <source>CSV files (*.csv);;All files (*)</source>
        <translation>CSV 文件 (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Sun shadows from the scene</source>
        <translation>场景对太阳的遮挡</translation>
    </message>
    <message>
        <source>On: the scene&apos;s own geometry shades the sun, so a surface behind a wall stays cool. Off: every element&apos;s sun visibility is its facing alone, as in an open field, and the shadow-edge correction is unavailable because it would restore the shadows.</source>
        <translation>开启：场景自身的几何体遮挡太阳，墙后的表面保持较凉。关闭：每个单元的太阳可见性仅取决于其朝向，如同空旷场地，此时阴影边缘修正不可用，因为它会把阴影恢复出来。</translation>
    </message>
    <message>
        <source>Sky and neighbour occlusion</source>
        <translation>天空与邻近表面遮挡</translation>
    </message>
    <message>
        <source>On: each element&apos;s sky fraction and its radiative exchange with neighbouring surfaces are measured from the scene. Off: no exchange with neighbours, and every sky fraction is 1 -- an open facet under the whole sky.</source>
        <translation>开启：每个单元的天空比例及其与邻近表面的辐射交换均按场景测得。关闭：不与邻近表面交换，且所有天空比例为 1——即处于整片天空之下的开阔面片。</translation>
    </message>
    <message>
        <source>Unavailable while sun shadows from the scene are off: the correction would restore them.</source>
        <translation>场景对太阳的遮挡关闭时不可用：该修正会把阴影恢复出来。</translation>
    </message>
</context>
<context>
    <name>TimelinePanel</name>
    <message>
        <source>Timeline</source>
        <translation>时间轴</translation>
    </message>
    <message>
        <source>Transport</source>
        <translation>走带</translation>
    </message>
    <message>
        <source>Create 0-10 s timeline (20 ticks/s)</source>
        <translation>创建 0–10 秒时间轴（每秒 20 时间刻）</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Tick</source>
        <translation type="vanished">时间刻</translation>
    </message>
    <message>
        <source>Time</source>
        <translation type="vanished">时间</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation type="vanished">模式</translation>
    </message>
    <message>
        <source>Speed</source>
        <translation type="vanished">速度</translation>
    </message>
    <message>
        <source>Loop</source>
        <translation>循环</translation>
    </message>
    <message>
        <source>Go to start (Alt+Home)</source>
        <translation>回到起点（Alt+Home）</translation>
    </message>
    <message>
        <source>Previous tick (Alt+Left)</source>
        <translation>上一时间刻（Alt+Left）</translation>
    </message>
    <message>
        <source>Pause (Ctrl+Space)</source>
        <translation type="vanished">暂停（Ctrl+Space）</translation>
    </message>
    <message>
        <source>Play (Ctrl+Space)</source>
        <translation type="vanished">播放（Ctrl+Space）</translation>
    </message>
    <message>
        <source>Tick:</source>
        <translation>时间刻：</translation>
    </message>
    <message>
        <source>Time:</source>
        <translation>时间：</translation>
    </message>
    <message>
        <source>Mode:</source>
        <translation>模式：</translation>
    </message>
    <message>
        <source>Speed:</source>
        <translation>速度：</translation>
    </message>
    <message>
        <source>Next tick (Alt+Right)</source>
        <translation>下一时间刻（Alt+Right）</translation>
    </message>
    <message>
        <source>Go to end (Alt+End)</source>
        <translation>跳到终点（Alt+End）</translation>
    </message>
    <message>
        <source>Real time</source>
        <translation>实时</translation>
    </message>
    <message>
        <source>Step when converged</source>
        <translation>收敛后步进</translation>
    </message>
    <message>
        <source>Real time advances on a timer. Step when converged waits for each frame to reach its sample target first, which is the only way to watch a path-traced sequence without watching the noise.</source>
        <translation>「实时」按定时器推进。「收敛后步进」会等每一帧达到目标采样数再前进——这是观看路径追踪序列时唯一不会只看到噪声的方式。</translation>
    </message>
    <message>
        <source>×%1</source>
        <translation>×%1</translation>
    </message>
    <message>
        <source>Multiplies the tick rate during playback. A timeline that spans a month is not watchable at one tick per twentieth of a second. Each tick still has to be rendered, so a high multiplier runs as fast as the frames allow, not faster.</source>
        <translation>播放时对时间刻速率的倍乘。跨度一个月的时间轴若每 1/20 秒一个时间刻是看不完的。每个时间刻仍需渲染，因此倍率很高时只会以画面允许的最快速度运行，不会更快。</translation>
    </message>
    <message>
        <source>This timeline has %1 ticks, more than the tick controls can represent. Seek with Time.</source>
        <translation>该时间轴有 %1 个时间刻，超出时间刻控件可表示的范围。请用时间框定位。</translation>
    </message>
    <message>
        <source>Tick %1 / %2 · %3</source>
        <translation>时间刻 %1 / %2 · %3</translation>
    </message>
    <message numerus="yes">
        <source>%n animated node(s)</source>
        <translation>
            <numerusform>%n 个运动节点</numerusform>
        </translation>
    </message>
    <message>
        <source>, </source>
        <translation>，</translation>
    </message>
    <message numerus="yes">
        <source>%n model(s)</source>
        <translation>
            <numerusform>%n 个模型</numerusform>
        </translation>
    </message>
    <message>
        <source>Thermal hour %1 h · geometry epoch %2 / %3 · %4 simulated s per clock s</source>
        <translation>热学时刻 %1 h · 热学几何分段 %2 / %3 · 每时钟秒 %4 模拟秒</translation>
    </message>
    <message>
        <source>Multiplies the tick rate during playback. A timeline that spans a month is not watchable at one tick per twentieth of a second.</source>
        <translation type="vanished">播放时对时间刻率的倍率。跨度一个月的时间轴，按每二十分之一秒一个时间刻是看不完的。</translation>
    </message>
    <message>
        <source>Moving the clock is not an edit: it does not enter the undo stack and does not mark the document modified. Saving records where it stands.</source>
        <translation>移动时钟不算编辑：它不进入撤销栈，也不会把文档标记为已修改。保存时仍会记录它停在哪里。</translation>
    </message>
    <message>
        <source>This scene declares no [timeline]. Add one, with [[models]] carrying a motion, to give it a clock.</source>
        <translation>本场景没有声明 [timeline]。加上一个，并让 [[models]] 带上运动轨迹，就有时钟了。</translation>
    </message>
    <message>
        <source>Pause (Alt+P)</source>
        <translation>暂停（Alt+P）</translation>
    </message>
    <message>
        <source>Play (Alt+P)</source>
        <translation>播放（Alt+P）</translation>
    </message>
    <message>
        <source>No timeline</source>
        <translation>无时间轴</translation>
    </message>
    <message>
        <source>Tick %1 / %2   %3   %4 animated node(s) over %5 model(s)</source>
        <translation type="vanished">时间刻 %1 / %2   %3   %5 个模型中有 %4 个运动节点</translation>
    </message>
    <message>
        <source>Thermal hour %1 h   geometry epoch %2 / %3   %4 simulated s per clock s</source>
        <translation type="vanished">热学时刻 %1 h   几何分段 %2 / %3   每时钟秒 %4 模拟秒</translation>
    </message>
    <message>
        <source>%1 s</source>
        <translation>%1 s</translation>
    </message>
    <message>
        <source>%1 d %2</source>
        <translation>%1 天 %2</translation>
    </message>
</context>
<context>
    <name>TitleBar</name>
    <message>
        <source>Minimise</source>
        <translation>最小化</translation>
    </message>
    <message>
        <source>Restore Down</source>
        <translation>向下还原</translation>
    </message>
    <message>
        <source>Maximise</source>
        <translation>最大化</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
</context>
<context>
    <name>UndoStack</name>
    <message>
        <source>Undo</source>
        <translation>撤销</translation>
    </message>
    <message>
        <source>Undo %1</source>
        <translation>撤销 %1</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
    <message>
        <source>Redo %1</source>
        <translation>重做 %1</translation>
    </message>
</context>
<context>
    <name>ViewportFrame</name>
    <message>
        <source>Spectral: %1</source>
        <translation>光谱：%1</translation>
    </message>
    <message>
        <source>Debug: %1</source>
        <translation>调试：%1</translation>
    </message>
    <message>
        <source>Preview only — not quantitative</source>
        <translation>仅供预览 —— 非定量结果</translation>
    </message>
    <message>
        <source>This band renders from RGB-averaged spectral albedo. Load measured spectral materials for quantitative work.</source>
        <translation>该波段使用 RGB 平均得到的光谱反照率渲染。如需定量分析，请载入实测光谱材质。</translation>
    </message>
    <message>
        <source>No scene loaded</source>
        <translation>尚未加载场景</translation>
    </message>
    <message>
        <source>Open a glTF, USD or TOML scene to start rendering.
Right-drag orbits the camera, middle-drag pans, the wheel zooms; G/R/T switch transform mode once a node is selected.</source>
        <translation>打开 glTF、USD 或 TOML 场景即可开始渲染。
右键拖动环绕相机，中键拖动平移，滚轮缩放视距；选中节点后按 G/R/T 切换变换模式。</translation>
    </message>
    <message>
        <source>Open Scene...</source>
        <translation>打开场景...</translation>
    </message>
    <message>
        <source>Recent scenes</source>
        <translation>最近使用的场景</translation>
    </message>
</context>
<context>
    <name>ViewportRenderer</name>
    <message>
        <source>Loading scene…</source>
        <translation>正在载入场景…</translation>
    </message>
    <message>
        <source>Switching spectral mode…</source>
        <translation>正在切换光谱模式…</translation>
    </message>
    <message>
        <source>Applying path controls…</source>
        <translation>正在应用路径追踪设置…</translation>
    </message>
    <message>
        <source>Switching debug visualization…</source>
        <translation>正在切换调试可视化…</translation>
    </message>
    <message>
        <source>scale %1, bias %2</source>
        <translation>缩放 %1，偏移 %2</translation>
    </message>
    <message>
        <source>fractional part only — original value not recoverable</source>
        <translation>仅保留小数部分 —— 无法还原原始数值</translation>
    </message>
    <message>
        <source>hashed — original value not recoverable</source>
        <translation>已哈希 —— 无法还原原始数值</translation>
    </message>
    <message>
        <source>colour-mapped — read against the colour bar</source>
        <translation>已伪彩映射 —— 请对照色标读取</translation>
    </message>
    <message>
        <source>no texture level here (miss, or no base-colour texture)</source>
        <translation>此处无纹理层级（未命中，或没有基础颜色纹理）</translation>
    </message>
    <message>
        <source>level %1</source>
        <translation>层级 %1</translation>
    </message>
    <message>
        <source>Solving the thermal field…</source>
        <translation>正在求解温度场…</translation>
    </message>
    <message>
        <source>Replaying this surface&apos;s thermal day…</source>
        <translation>正在回放该表面全天的温度…</translation>
    </message>
</context>
<context>
    <name>WorkspaceManager</name>
    <message>
        <source>Layout</source>
        <translation>布景</translation>
    </message>
    <message>
        <source>Environment &amp;&amp; Spectral</source>
        <translation>环境与光谱</translation>
    </message>
    <message>
        <source>Material Prep</source>
        <translation>材质制备</translation>
    </message>
    <message>
        <source>Debug</source>
        <translation>调试</translation>
    </message>
</context>
<context>
    <name>catalog</name>
    <message>
        <source>Geometry</source>
        <translation>几何</translation>
    </message>
    <message>
        <source>Material</source>
        <translation>材质</translation>
    </message>
    <message>
        <source>Lighting</source>
        <translation>光照</translation>
    </message>
    <message>
        <source>BRDF</source>
        <translation>BRDF</translation>
    </message>
    <message>
        <source>IBL</source>
        <translation>IBL</translation>
    </message>
    <message>
        <source>Spectral</source>
        <translation>光谱</translation>
    </message>
    <message>
        <source>Infrared</source>
        <translation>红外</translation>
    </message>
    <message>
        <source>Geometry Diagnostics</source>
        <translation>几何诊断</translation>
    </message>
    <message>
        <source>None (Normal Rendering)</source>
        <translation>无（正常渲染）</translation>
    </message>
    <message>
        <source>World Position</source>
        <translation>世界坐标位置</translation>
    </message>
    <message>
        <source>Geometric Normal</source>
        <translation>几何法线</translation>
    </message>
    <message>
        <source>Shaded Normal</source>
        <translation>着色法线</translation>
    </message>
    <message>
        <source>Tangent</source>
        <translation>切线</translation>
    </message>
    <message>
        <source>UV Coordinates</source>
        <translation>UV 坐标</translation>
    </message>
    <message>
        <source>Material ID</source>
        <translation>材质 ID</translation>
    </message>
    <message>
        <source>Triangle ID</source>
        <translation>三角形 ID</translation>
    </message>
    <message>
        <source>Barycentric Coords</source>
        <translation>重心坐标</translation>
    </message>
    <message>
        <source>Base Color (Albedo)</source>
        <translation>基础色（反照率）</translation>
    </message>
    <message>
        <source>Metallic</source>
        <translation>金属度</translation>
    </message>
    <message>
        <source>Roughness</source>
        <translation>粗糙度</translation>
    </message>
    <message>
        <source>Normal Map Delta</source>
        <translation>法线贴图偏移</translation>
    </message>
    <message>
        <source>Emissive</source>
        <translation>自发光</translation>
    </message>
    <message>
        <source>Alpha</source>
        <translation>不透明度</translation>
    </message>
    <message>
        <source>Texture LOD</source>
        <translation>纹理 LOD 等级</translation>
    </message>
    <message>
        <source>N dot L</source>
        <translation>N·L</translation>
    </message>
    <message>
        <source>N dot V</source>
        <translation>N·V</translation>
    </message>
    <message>
        <source>Direct Sun</source>
        <translation>直射太阳光</translation>
    </message>
    <message>
        <source>Diffuse</source>
        <translation>漫反射</translation>
    </message>
    <message>
        <source>Atmospheric Transmittance</source>
        <translation>大气透过率</translation>
    </message>
    <message>
        <source>Fresnel F0</source>
        <translation>菲涅尔 F0</translation>
    </message>
    <message>
        <source>Fresnel</source>
        <translation>菲涅尔</translation>
    </message>
    <message>
        <source>Full BRDF</source>
        <translation>完整 BRDF</translation>
    </message>
    <message>
        <source>Specular D (GGX)</source>
        <translation>高光 D 项（GGX）</translation>
    </message>
    <message>
        <source>Specular G (Smith)</source>
        <translation>高光 G 项（Smith）</translation>
    </message>
    <message>
        <source>Reflection Direction</source>
        <translation>反射方向</translation>
    </message>
    <message>
        <source>Prefiltered Environment</source>
        <translation>预滤波环境贴图</translation>
    </message>
    <message>
        <source>BRDF LUT</source>
        <translation>BRDF 查找表</translation>
    </message>
    <message>
        <source>IBL Specular</source>
        <translation>IBL 高光</translation>
    </message>
    <message>
        <source>Sky Ambient</source>
        <translation>天空环境光</translation>
    </message>
    <message>
        <source>XYZ Tristimulus</source>
        <translation>XYZ 三刺激值</translation>
    </message>
    <message>
        <source>Before Chroma Correction</source>
        <translation>色度校正前</translation>
    </message>
    <message>
        <source>Spectral Reflectance @550nm</source>
        <translation>550 nm 处光谱反射率</translation>
    </message>
    <message>
        <source>Surface Temperature</source>
        <translation>表面温度</translation>
    </message>
    <message>
        <source>IR Emissivity</source>
        <translation>红外发射率</translation>
    </message>
    <message>
        <source>IR Emission</source>
        <translation>红外自发辐射</translation>
    </message>
    <message>
        <source>IR Reflection</source>
        <translation>红外反射</translation>
    </message>
    <message>
        <source>Response to Shade</source>
        <translation>对遮挡的响应</translation>
    </message>
    <message>
        <source>Response to a Parameter</source>
        <translation>对参数的响应</translation>
    </message>
    <message>
        <source>Vertex Positions (Hash)</source>
        <translation>顶点位置（哈希）</translation>
    </message>
    <message>
        <source>Index Values</source>
        <translation>索引值</translation>
    </message>
    <message>
        <source>Instance ID</source>
        <translation>实例 ID</translation>
    </message>
    <message>
        <source>Primitive ID</source>
        <translation>图元 ID</translation>
    </message>
    <message>
        <source>Index Buffer Position</source>
        <translation>索引缓冲区位置</translation>
    </message>
    <message>
        <source>V0 Position</source>
        <translation>V0 位置</translation>
    </message>
    <message>
        <source>Raw idx0</source>
        <translation>原始 idx0</translation>
    </message>
    <message>
        <source>V0 Raw (clamped)</source>
        <translation>V0 原始值（钳制）</translation>
    </message>
    <message>
        <source>Unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <source>Standard rendering output. No debug visualization.</source>
        <translation>常规渲染输出，不做调试可视化。</translation>
    </message>
    <message>
        <source>World-space hit position. RGB = fractional XYZ coordinates.</source>
        <translation>世界空间命中点位置。RGB 对应 XYZ 坐标的小数部分。</translation>
    </message>
    <message>
        <source>Raw geometric normal from triangle vertices (before normal mapping).</source>
        <translation>由三角形顶点得到的原始几何法线（未叠加法线贴图）。</translation>
    </message>
    <message>
        <source>Final shading normal after interpolation and normal map application.</source>
        <translation>插值并叠加法线贴图之后的最终着色法线。</translation>
    </message>
    <message>
        <source>Tangent vector for normal mapping. Used for TBN matrix construction.</source>
        <translation>用于法线贴图的切线向量，构建 TBN 矩阵时使用。</translation>
    </message>
    <message>
        <source>Texture coordinates. RG = fractional UV, useful for texture mapping debug.</source>
        <translation>纹理坐标。RG 为 UV 的小数部分，便于排查贴图映射问题。</translation>
    </message>
    <message>
        <source>Material index visualized as distinct colors. Each material gets unique color.</source>
        <translation>把材质索引映射为不同颜色，每种材质对应一种颜色。</translation>
    </message>
    <message>
        <source>Primitive (triangle) index. Useful for mesh topology inspection.</source>
        <translation>图元（三角形）索引，便于检查网格拓扑。</translation>
    </message>
    <message>
        <source>Barycentric coordinates within triangle. RGB = weights at 3 vertices.</source>
        <translation>三角形内的重心坐标，RGB 对应三个顶点的权重。</translation>
    </message>
    <message>
        <source>Albedo/base color from texture or material parameters.</source>
        <translation>来自贴图或材质参数的反照率／基础色。</translation>
    </message>
    <message>
        <source>Metallic parameter. 0 = dielectric, 1 = metal.</source>
        <translation>金属度参数。0 为电介质，1 为金属。</translation>
    </message>
    <message>
        <source>Roughness parameter. 0 = mirror smooth, 1 = fully rough.</source>
        <translation>粗糙度参数。0 为镜面光滑，1 为完全粗糙。</translation>
    </message>
    <message>
        <source>Normal map perturbation from surface normal.</source>
        <translation>法线贴图相对表面法线的扰动量。</translation>
    </message>
    <message>
        <source>Emissive color/intensity. Self-illumination without external lighting.</source>
        <translation>自发光颜色／强度，不依赖外部光照。</translation>
    </message>
    <message>
        <source>Alpha/opacity value. 1 = opaque, 0 = transparent.</source>
        <translation>不透明度值。1 为不透明，0 为全透明。</translation>
    </message>
    <message>
        <source>Mip level the base-colour fetch reads: dark blue = level 0, then cyan, green, yellow, red = level 12 or coarser; a darker line marks each whole level, grey = no base-colour texture. Hover for the number.</source>
        <translation>基础颜色采样所读取的 mip 层级：深蓝 = 0 级，依次为青、绿、黄，红 = 12 级或更粗；每个整数层级处有一条较暗的线，灰色 = 没有基础颜色纹理。悬停可读取数值。</translation>
    </message>
    <message>
        <source>Dot product of normal and light direction. Basic diffuse term.</source>
        <translation>法线与光照方向的点积，即基础漫反射项。</translation>
    </message>
    <message>
        <source>Dot product of normal and view direction. Affects Fresnel and specular.</source>
        <translation>法线与视线方向的点积，影响菲涅尔与高光。</translation>
    </message>
    <message>
        <source>Direct sunlight contribution after shadowing and attenuation.</source>
        <translation>经过阴影与衰减之后的太阳直射光贡献。</translation>
    </message>
    <message>
        <source>Diffuse lighting term: kD * albedo * NdotL.</source>
        <translation>漫反射光照项：kD × 反照率 × N·L。</translation>
    </message>
    <message>
        <source>Atmospheric transmittance factor from scattering/absorption LUT.</source>
        <translation>取自散射／吸收查找表的大气透过率因子。</translation>
    </message>
    <message>
        <source>Base reflectivity at normal incidence. Depends on metallic and IOR.</source>
        <translation>垂直入射时的基础反射率，取决于金属度与折射率。</translation>
    </message>
    <message>
        <source>Fresnel reflectance at current viewing angle (Schlick approximation).</source>
        <translation>当前视角下的菲涅尔反射率（Schlick 近似）。</translation>
    </message>
    <message>
        <source>Complete Cook-Torrance BRDF evaluation: D * G * F / (4 * NdotL * NdotV).</source>
        <translation>完整的 Cook-Torrance BRDF 求值：D × G × F ÷ (4 × N·L × N·V)。</translation>
    </message>
    <message>
        <source>GGX/Trowbridge-Reitz normal distribution function.</source>
        <translation>GGX／Trowbridge-Reitz 法线分布函数。</translation>
    </message>
    <message>
        <source>Smith geometry/masking-shadowing function.</source>
        <translation>Smith 几何遮蔽－阴影函数。</translation>
    </message>
    <message>
        <source>Mirror reflection direction for environment map sampling.</source>
        <translation>用于采样环境贴图的镜面反射方向。</translation>
    </message>
    <message>
        <source>Pre-filtered environment map sample at current roughness level.</source>
        <translation>当前粗糙度下的预滤波环境贴图采样值。</translation>
    </message>
    <message>
        <source>BRDF integration LUT sample. RG = scale and bias for split-sum.</source>
        <translation>BRDF 积分查找表采样值，RG 为分裂求和法的缩放与偏移。</translation>
    </message>
    <message>
        <source>Final IBL specular contribution: prefiltered * (F * scale + bias).</source>
        <translation>最终的 IBL 高光贡献：预滤波值 × (F × 缩放 + 偏移)。</translation>
    </message>
    <message>
        <source>Ambient sky lighting contribution (diffuse IBL).</source>
        <translation>天空环境光贡献（漫反射 IBL）。</translation>
    </message>
    <message>
        <source>CIE XYZ tristimulus values from spectral integration. Before RGB conversion.</source>
        <translation>光谱积分得到的 CIE XYZ 三刺激值，尚未转换为 RGB。</translation>
    </message>
    <message>
        <source>Linear RGB before chromaticity correction. May show color shifts.</source>
        <translation>色度校正之前的线性 RGB，可能存在色偏。</translation>
    </message>
    <message>
        <source>Material spectral reflectance sampled at 550 nm (green reference).</source>
        <translation>材质在 550 nm（绿光参考波长）处的光谱反射率。</translation>
    </message>
    <message>
        <source>Surface temperature in Kelvin. Blue = cold, red = hot (colormap).</source>
        <translation>以开尔文为单位的表面温度。蓝色偏冷，红色偏热（伪彩映射）。</translation>
    </message>
    <message>
        <source>IR emissivity factor. 1 = perfect blackbody, 0 = perfect reflector.</source>
        <translation>红外发射率。1 为理想黑体，0 为理想反射体。</translation>
    </message>
    <message>
        <source>Thermal emission contribution: emissivity * Planck(T, lambda).</source>
        <translation>热辐射贡献：发射率 × 普朗克函数 Planck(T, λ)。</translation>
    </message>
    <message>
        <source>IR reflection of ambient thermal radiation.</source>
        <translation>对环境热辐射的红外反射。</translation>
    </message>
    <message>
        <source>How many kelvin a surface would move between full shade and full sun. Where it is high, a triangle straddling a shadow edge is averaging two temperatures that are far apart, and a finer mesh would have said something different.</source>
        <translation>表面在全遮挡与全日照之间会移动多少开尔文。数值高处，跨越阴影边缘的三角形正在平均两个相差很大的温度，更细的网格会给出不同的结果。</translation>
    </message>
    <message>
        <source>How the temperature answers to the material parameter being previewed: blue where raising it cools the surface, red where it warms it. Needs that parameter in the solve&apos;s sensitivity list.</source>
        <translation>温度对当前预览的材质参数的响应：蓝色表示提高该参数会使表面变冷，红色表示会变热。需要该参数出现在求解的灵敏度列表中。</translation>
    </message>
    <message>
        <source>Hash of 3 vertex positions. The same face should show similar colors. Different colors on one face mean index corruption.</source>
        <translation>三个顶点位置的哈希值。同一面应显示相近的颜色；同一面出现不同颜色说明索引已损坏。</translation>
    </message>
    <message>
        <source>Triangle vertex indices as RGB (normalized by 32). For a cube: idx 0-23.</source>
        <translation>以 RGB 表示的三角形顶点索引（除以 32 归一化）。立方体为 idx 0–23。</translation>
    </message>
    <message>
        <source>TLAS instance index. Verifies instance-to-geometry mapping.</source>
        <translation>TLAS 实例索引，用于验证实例到几何体的映射。</translation>
    </message>
    <message>
        <source>PrimitiveIndex() value. R = id/12 (gradient), G = alternating, B = even/odd. For a cube: 12 distinct triangles with a smooth R gradient.</source>
        <translation>PrimitiveIndex() 的取值。R = id/12（渐变），G 交替，B 表示奇偶。立方体应显示 12 个三角形，R 通道平滑渐变。</translation>
    </message>
    <message>
        <source>Index buffer read position. R = basePos/36, G = offset/36, B = primID/12. For a single BLAS, G should be 0.</source>
        <translation>索引缓冲区读取位置。R = basePos/36，G = offset/36，B = primID/12。只有一个 BLAS 时 G 应为 0。</translation>
    </message>
    <message>
        <source>First vertex (v0) position mapped to 0-1 using frac(). For a ±1 cube: 0 for both +1 and -1, 0.5 for 0.</source>
        <translation>用 frac() 把首顶点 v0 的位置映射到 0–1。±1 立方体上 +1 与 −1 都显示为 0，0 显示为 0.5。</translation>
    </message>
    <message>
        <source>Raw idx0 value. R = idx0/32, G = readAddr/32, B = offset/32. For a cube: R should be 0-0.72 (idx 0-23). G = R when offset is 0.</source>
        <translation>原始 idx0 取值。R = idx0/32，G = readAddr/32，B = offset/32。立方体上 R 应在 0–0.72（idx 0–23）之间；offset 为 0 时 G 等于 R。</translation>
    </message>
    <message>
        <source>v0 position clamped (not frac). -1 maps to 0, 0 to 0.5, +1 to 1. For a cube: only 0 or 1, never 0.5.</source>
        <translation>对 v0 位置做钳制（而非取小数）。−1 映射为 0，0 映射为 0.5，+1 映射为 1。立方体上只应出现 0 或 1，不应出现 0.5。</translation>
    </message>
    <message>
        <source>Unknown debug mode.</source>
        <translation>未知的调试模式。</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Reading a debug image&lt;/h3&gt;&lt;p&gt;&lt;b&gt;Color encoding&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Vectors&lt;/b&gt; — (V+1)/2 maps the [-1,1] range onto [0,1] RGB.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Scalars&lt;/b&gt; — grayscale intensity.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Identifiers&lt;/b&gt; — hashed to distinct colors.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Temperature&lt;/b&gt; — blue (cold) through red (hot).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;&lt;b&gt;Where to start&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Shaded Normal&lt;/b&gt; — check that normal mapping is applied.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Material ID&lt;/b&gt; — verify which material each surface resolved to.&lt;/li&gt;&lt;li&gt;&lt;b&gt;XYZ Tristimulus&lt;/b&gt; — debug spectral integration before RGB conversion.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Geometry Diagnostics&lt;/b&gt; — only useful when a mesh renders as noise; they expose index and vertex buffer addressing directly.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Hover the viewport with a debug mode active to read the raw value under the cursor in the status bar.&lt;/p&gt;</source>
        <translation>&lt;h3&gt;如何解读调试图像&lt;/h3&gt;&lt;p&gt;&lt;b&gt;颜色编码&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;向量&lt;/b&gt;——按 (V+1)/2 把 [−1,1] 映射到 [0,1] 的 RGB。&lt;/li&gt;&lt;li&gt;&lt;b&gt;标量&lt;/b&gt;——灰度亮度。&lt;/li&gt;&lt;li&gt;&lt;b&gt;标识符&lt;/b&gt;——哈希为互不相同的颜色。&lt;/li&gt;&lt;li&gt;&lt;b&gt;温度&lt;/b&gt;——由蓝（冷）过渡到红（热）。&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;&lt;b&gt;从哪里入手&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;着色法线&lt;/b&gt;——确认法线贴图是否生效。&lt;/li&gt;&lt;li&gt;&lt;b&gt;材质 ID&lt;/b&gt;——确认每个表面实际解析到哪种材质。&lt;/li&gt;&lt;li&gt;&lt;b&gt;XYZ 三刺激值&lt;/b&gt;——在转换为 RGB 之前排查光谱积分。&lt;/li&gt;&lt;li&gt;&lt;b&gt;几何诊断&lt;/b&gt;——只有当网格渲染成噪点时才有用，它们直接暴露索引与顶点缓冲区的寻址情况。&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;启用调试模式后把光标悬停在视口上，状态栏会显示光标处的原始数值。&lt;/p&gt;</translation>
    </message>
    <message>
        <source>%1-%2 μm</source>
        <translation>%1–%2 μm</translation>
    </message>
    <message>
        <source>%1-%2 nm</source>
        <translation>%1–%2 nm</translation>
    </message>
    <message>
        <source>Single Wavelength</source>
        <translation>单波长</translation>
    </message>
    <message>
        <source>RGB (Default)</source>
        <translation>RGB（默认）</translation>
    </message>
    <message>
        <source>VIS (Sampled Wavelengths)</source>
        <translation>可见光（采样波长）</translation>
    </message>
    <message>
        <source>VIS Fused (32-band Spectral)</source>
        <translation>可见光融合（32 波段光谱）</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>Fast RGB rendering, no spectral integration. Best for real-time preview.</source>
        <translation>快速 RGB 渲染，不做光谱积分，适合实时预览。</translation>
    </message>
    <message>
        <source>Four sampled wavelengths a path, weighted into CIE XYZ. Follows refraction wavelength by wavelength; converges with samples rather than being exact at one.</source>
        <translation>每条路径四个采样波长，加权进 CIE XYZ。逐波长跟随折射；靠样本数收敛，而非在单一样本处精确。</translation>
    </message>
    <message>
        <source>32-wavelength spectral integration with CIE XYZ color matching. No variance in wavelength, so it is the reference the sampled mode is measured against.</source>
        <translation>32 个波长的光谱积分，配合 CIE XYZ 配色函数。波长上没有方差，因此用作采样模式的比对基准。</translation>
    </message>
    <message>
        <source>Monochromatic rendering at a single wavelength. Useful for spectral analysis and wavelength-specific effects.</source>
        <translation>在单一波长下做单色渲染，适合光谱分析与波长相关效应。</translation>
    </message>
    <message>
        <source>Near-Infrared (%1). Reflected solar radiation, vegetation analysis, and night vision.</source>
        <translation>近红外（%1）。用于反射太阳辐射、植被分析与夜视。</translation>
    </message>
    <message>
        <source>Short-Wave Infrared (%1). Moisture detection, material identification, and imaging through haze.</source>
        <translation>短波红外（%1）。用于水分探测、材料识别与透雾成像。</translation>
    </message>
    <message>
        <source>Mid-Wave Infrared (%1). Thermal imaging for hot objects, engine exhaust, and fire detection.</source>
        <translation>中波红外（%1）。用于高温目标、发动机尾焰与火情探测的热成像。</translation>
    </message>
    <message>
        <source>Long-Wave Infrared (%1). Thermal imaging for room-temperature objects, people, and buildings.</source>
        <translation>长波红外（%1）。用于常温物体、人体与建筑的热成像。</translation>
    </message>
    <message>
        <source>Unknown spectral mode.</source>
        <translation>未知的光谱模式。</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>预览</translation>
    </message>
    <message>
        <source>Draft</source>
        <translation>草稿</translation>
    </message>
    <message>
        <source>Medium</source>
        <translation>中等</translation>
    </message>
    <message>
        <source>High</source>
        <translation>高</translation>
    </message>
    <message>
        <source>Very High</source>
        <translation>很高</translation>
    </message>
    <message>
        <source>Production</source>
        <translation>成品</translation>
    </message>
    <message>
        <source>Infinite (∞)</source>
        <translation>无限 (∞)</translation>
    </message>
    <message>
        <source>%1 (%2 spp)</source>
        <translation>%1（%2 采样／像素）</translation>
    </message>
    <message>
        <source>Auto (follow the scene)</source>
        <translation>自动（跟随场景）</translation>
    </message>
    <message>
        <source>On</source>
        <translation>开启</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Auto (by band)</source>
        <translation>自动（按波段）</translation>
    </message>
    <message>
        <source>Scale</source>
        <translation>缩放</translation>
    </message>
    <message>
        <source>Fixed exposure</source>
        <translation>固定曝光</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>局部色调映射</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>直方图均衡</translation>
    </message>
    <message>
        <source>CLAHE</source>
        <translation>CLAHE</translation>
    </message>
    <message>
        <source>Greyscale (white-hot)</source>
        <translation>灰度（白热）</translation>
    </message>
    <message>
        <source>Inverted (black-hot)</source>
        <translation>反相（黑热）</translation>
    </message>
    <message>
        <source>Ironbow</source>
        <translation>铁红</translation>
    </message>
    <message>
        <source>Rainbow (false colour)</source>
        <translation>彩虹（伪彩色）</translation>
    </message>
    <message>
        <source>Viridis (perceptually uniform)</source>
        <translation>Viridis（感知均匀）</translation>
    </message>
</context>
<context>
    <name>uiplot::SpectrumPlotWidget</name>
    <message>
        <source>Wavelength (nm)</source>
        <translation>波长 (nm)</translation>
    </message>
</context>
<context>
    <name>uiplot::TrajectoryPlotWidget</name>
    <message>
        <source>Surface</source>
        <translation>表面</translation>
    </message>
    <message>
        <source>Back face</source>
        <translation>背面</translation>
    </message>
    <message>
        <source>Sun</source>
        <translation>太阳</translation>
    </message>
    <message>
        <source>Long wave</source>
        <translation>长波</translation>
    </message>
    <message>
        <source>Convection</source>
        <translation>对流</translation>
    </message>
    <message>
        <source>Evaporation</source>
        <translation>蒸发</translation>
    </message>
    <message>
        <source>Into the slab</source>
        <translation>导入板内</translation>
    </message>
    <message>
        <source>Across edges</source>
        <translation>跨边传导</translation>
    </message>
    <message>
        <source>Hour</source>
        <translation>时刻</translation>
    </message>
    <message>
        <source>Surface temperature (K)</source>
        <translation>表面温度 (K)</translation>
    </message>
    <message>
        <source>Flux into the surface (W/m²)</source>
        <translation>流入表面的热流 (W/m²)</translation>
    </message>
    <message>
        <source>Temperature (K)</source>
        <translation type="vanished">温度 (K)</translation>
    </message>
    <message>
        <source>Flux (W/m2), into the surface</source>
        <translation type="vanished">热流 (W/m2)，以流入表面为正</translation>
    </message>
    <message>
        <source>No flux breakdown: this solve ran on a stepper that does not decompose its own energy balance.</source>
        <translation>无热流分解：本次求解所用的步进器不分解自身的能量平衡。</translation>
    </message>
</context>
</TS>
