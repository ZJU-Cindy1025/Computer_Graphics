        #version 330 core

        in vec3 fPosition;
        in vec3 fNormal;
        out vec4 color;

        // material data structure declaration
        struct Material {
        	vec3 kd;
        	vec3 ka;
        };

        // directional light data structure declaration
        struct DirectionalLight {
        	vec3 direction;
        	float intensity;
        	vec3 color;
        };

        // spot light data structure declaration
        struct SpotLight {
        	vec3 position;
        	vec3 direction;
        	float intensity;
        	vec3 color;
        	float angle;
        	float kc;
        	float kl;
        	float kq;
        };

        // ambient light data structure declaration
        struct AmbientLight {
        	vec3 color;
        	float intensity;
        };

        // uniform variables
        uniform Material material;
        uniform AmbientLight ambientLight;

        // uniform variables
        uniform DirectionalLight directionalLight;
        uniform SpotLight spotLight;
        uniform vec3 viewPosition;

        vec3 calcDirectionalLight(vec3 normal) {
        	vec3 lightDir = normalize(-directionalLight.direction);
        	vec3 diffuse = directionalLight.color * max(dot(lightDir, normal), 0.0f) * material.kd;
        	return directionalLight.intensity * diffuse ;
        }

        vec3 calcSpotLight(vec3 normal) {
        	vec3 lightDir = normalize(spotLight.position - fPosition);
        	float theta = acos(-dot(lightDir, normalize(spotLight.direction)));
        	if (theta > spotLight.angle) {
        		return vec3(0.0f, 0.0f, 0.0f);
        	}
        	vec3 diffuse = spotLight.color * max(dot(lightDir, normal), 0.0f) * material.kd;
        	float distance = length(spotLight.position - fPosition);
        	float attenuation = 1.0f / (spotLight.kc + spotLight.kl * distance + spotLight.kq * distance * distance);
        	return spotLight.intensity * attenuation * diffuse;
        }

        vec3 calcSpecularLight(vec3 normal){
        	float specularStrength = 0.5;
        	vec3 lightDir = normalize(-directionalLight.direction);
        	vec3 viewDir = normalize(viewPosition - fPosition);
        	vec3 reflectDir = reflect(-lightDir, normal);
        	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
        	vec3 specular = specularStrength * spec * directionalLight.color;
        	return specular;
        }

        void main() {
        	vec3 ambient = material.ka * ambientLight.color * ambientLight.intensity;
        	vec3 normal = normalize(fNormal);
        	vec3 diffuse = calcDirectionalLight(normal) + calcSpotLight(normal);
        	vec3 specular = calcSpecularLight(normal);
        	//add
        	color = vec4(ambient+diffuse+specular, 1.0);
        };