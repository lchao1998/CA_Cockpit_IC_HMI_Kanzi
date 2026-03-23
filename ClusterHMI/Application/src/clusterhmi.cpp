// Use kanzi.hpp only when you are learning to develop Kanzi applications.
// To improve compilation time in production projects, include only the header files of the Kanzi functionality you are using.
#include <kanzi/kanzi.hpp>

#if defined(ADAS_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <adas_code_behind_module.hpp>
#endif

#if defined(TRIPCOMPUTER_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <tripcomputer_code_behind_module.hpp>
#endif

#if defined(WARNING_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <warning_code_behind_module.hpp>
#endif

#if defined(GAUGE_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <gauge_code_behind_module.hpp>
#endif

#if defined(TELLTALE_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <telltale_code_behind_module.hpp>
#endif

#if defined(BASEINFO_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
# include <baseinfo_code_behind_module.hpp>
#endif

#if defined(CLUSTERHMI_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
#include <ClusterHMI_code_behind_module.hpp>
#endif

using namespace kanzi;

class ClusterHMI : public ExampleApplication
{
public:

    void onConfigure(ApplicationProperties& configuration) override
    {
        configuration.binaryName = "clusterhmi.kzb.cfg";
    }

    void onProjectLoaded() override
    {
        // Project file has been loaded from .kzb file.

        // Add initialization code here.
    }

    void registerMetadataOverride(ObjectFactory& factory) override
    {
        ExampleApplication::registerMetadataOverride(factory);

#if defined(CLUSTERHMI_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        ClusterHMICodeBehindModule::registerModule(getDomain());
#endif

#if defined(ADAS_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        AdasCodeBehindModule::registerModule(getDomain());
#endif

#if defined(TRIPCOMPUTER_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        TripComputerCodeBehindModule::registerModule(getDomain());
#endif

#if defined(WARNING_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        WarningCodeBehindModule::registerModule(getDomain());
#endif

#if defined(GAUGE_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        GaugeCodeBehindModule::registerModule(getDomain());
#endif

#if defined(TELLTALE_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        TelltaleCodeBehindModule::registerModule(getDomain());
#endif

#if defined(BASEINFO_CODE_BEHIND_API) && !defined(ANDROID) && !defined(KANZI_API_IMPORT)
        BaseInfoCodeBehindModule::registerModule(getDomain());
#endif
    }
};

Application* createApplication()
{
    return new ClusterHMI;
}
