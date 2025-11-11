module.exports = {


    flowFile: 'flows.json',
    flowFilePretty: true,
	
	// Move admin panel / editor to localhost:1800/admin/
    httpAdminRoot: '/admin',
	// Set authentication for access to the admin panel / editor
    adminAuth: {
        type: "credentials",
        users: [{
            username: "admin",
            password: "admin-password-hash",
            permissions: "*"
        }]
    },

	// Set authentication to access the user interface
    httpNodeAuth: {user:"door_user",pass:"user-password-hash"},
	// Show user interface at webroot localhost:1800
	ui: { path: "/" },
    uiPort: process.env.PORT || 1880,

	/*
	// The rest is from default settings.js
	*/
	
    diagnostics: {
        enabled: true,
        ui: true,
    },

    runtimeState: {
        enabled: false,
        ui: false,
    },
    
    logging: {
        console: {
            level: "info",
            metrics: false,
            audit: false
        }
    },

    exportGlobalContextKeys: false,

    externalModules: {
    },


    editorTheme: {
        
        palette: {
        },

        projects: {
            enabled: false,
            workflow: {
                mode: "manual"
            }
        },

        codeEditor: {
            lib: "monaco",
            options: {
            }
        },

        markdownEditor: {
            mermaid: {
                enabled: true
            }
        },

        multiplayer: {
            enabled: false
        },
    },

    functionExternalModules: true,
    functionTimeout: 0,

    functionGlobalContext: {
    },

  



    debugMaxLength: 1000,

 
    mqttReconnectTime: 15000,
    serialReconnectTime: 15000,

 
}
